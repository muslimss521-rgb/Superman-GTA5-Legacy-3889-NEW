"""Stage the user's intact powers module with static Superboost pose."""
import argparse
import configparser
import hashlib
from pathlib import Path
import re
import shutil
import struct
import zlib

ROOT = Path(__file__).resolve().parents[1]
ENGINE = '0c8ffd1c4703fa40594573a1db23f7e38c28ae9382d760cee6812339ef5b4928'


def read_settings(text):
    cfg = configparser.ConfigParser(interpolation=None, inline_comment_prefixes=(';',))
    cfg.optionxform = str
    cfg.read_string(text)
    return {(section, key): value for section in cfg.sections()
            for key, value in cfg[section].items()}


def adapt(text, clips):
    original = read_settings(text)
    if len(original) != 513 or len({s for s, _ in original}) != 31:
        raise ValueError('Expected the complete 31-section Superman.ini')
    edits = {}
    for state, (dictionary, name) in zip(('Hover', 'Fly', 'Supersonic'), clips):
        edits['Flight', state + 'Dict'] = dictionary
        edits['Flight', state + 'Anim'] = name
    edits['Animations', 'Takeoff'] = '|'.join((*clips[0], '0'))
    # Keep both animation fields empty while supplying the impact time.
    edits['Animations', 'Landing'] = '||0'
    lines = text.splitlines()
    section = ''
    for i, line in enumerate(lines):
        if line.startswith('['):
            section = line.partition(']')[0][1:]
        key, sep, value = line.partition('=')
        field = section, key.strip()
        if sep and field in edits:
            lines[i] = key + '= ' + edits[field]
    result = '\r\n'.join(lines) + '\r\n'
    if read_settings(result) != {**original, **edits}:
        raise ValueError('INI verification failed')
    return result


def fixed_superboost(asset):
    # This layout applies only to the project clip at this exact revision.
    if hashlib.sha256(asset).hexdigest() != '332c8db68279849b0e2b942d5924148515989c9c2100c54ff74d3826141e733d':
        raise ValueError('Unknown Superboost YCD revision')
    data = bytearray(zlib.decompress(asset[16:], -15))
    sequence = 0x1438
    offset = struct.unpack_from('<I', data, sequence + 12)[0]
    count, stride = struct.unpack_from('<HH', data, sequence + 22)
    begin = sequence + 32 + offset
    end = begin + count * stride
    channels = struct.unpack_from('<9H', data, end)
    if (count, stride, channels) != (30, 30, (74, 103, 0, 0, 15, 0, 0, 5, 0)):
        raise ValueError('Unexpected animation channels')
    # This sequence stores independent quantized values per frame.
    # Preserve the original dictionary, skeleton, duration and channel metadata.
    data[begin:end] = data[end-stride:end] * count
    compressor = zlib.compressobj(9, zlib.DEFLATED, -15)
    return asset[:16] + compressor.compress(data) + compressor.flush()


def stage(engine, output):
    if hashlib.sha256(engine.read_bytes()).hexdigest() != ENGINE:
        raise ValueError('Unexpected Superman.asi build')
    clips = re.findall(r'\{"(gtaxdev@\w+)", "(\w+)"\}',
                       (ROOT/'src/animation/flight_clips.h').read_text())
    if len(clips) != 3:
        raise ValueError('Expected exactly three flight clips')
    ini = adapt(engine.with_suffix('.ini').read_text(encoding='utf-8-sig'), clips)
    assets = [ROOT/'anims'/(d+'.ycd') for d, _ in clips]
    for asset in assets:
        if asset.read_bytes()[:4] != b'RSC7':
            raise ValueError('Invalid YCD: ' + asset.name)
    frozen = fixed_superboost(assets[2].read_bytes())
    output.mkdir(parents=True, exist_ok=False)
    game = output/'GTA5'
    game.mkdir()
    shutil.copyfile(engine, game/'Superman.asi')
    (game/'Superman.ini').write_bytes(ini.encode('utf-8'))
    (output/'anims').mkdir()
    (output/'anims'/assets[2].name).write_bytes(frozen)
    for asset in assets[:2]:
        shutil.copyfile(asset, output/'anims'/asset.name)
    sfx = engine.parent/'Superman_SFX'
    if sfx.is_dir():
        (game/'Superman_SFX').mkdir()
        for audio in sfx.glob('*.wav'):
            shutil.copyfile(audio, game/'Superman_SFX'/audio.name)
    shutil.copyfile(ROOT/'docs/FULL_RU.md', output/'README_RU.md')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    for name in ('engine', 'output'):
        parser.add_argument(name, type=Path)
    args = parser.parse_args()
    stage(args.engine, args.output)
