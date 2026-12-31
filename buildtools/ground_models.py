"""Build the models-only OpenIV package from the user's Legacy V2.2 ZIP or OIV."""
import argparse
import hashlib
from io import BytesIO
from pathlib import Path
import xml.etree.ElementTree as ET
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

MODELS = {
    'nibsuper_ground_break_asphalt': '856df24202deaa7ad4af369d4d7da1cf49024c8ef90cee23c8884bc1e777bbdf',
    'nibsuper_ground_break1': 'c998a8a313de3480b1d0267f3601de2087ebdbff08cf7928cd1db7c9a3f631b2',
    'nibsuper_ground_break_sand': '06fb393f0e57d84329c04ec44b6e160407e1d6fabd38fe0d408abdd4f989187e',
    'nibsuper_ground_break_terrain': '0d40e168e4adeac0b6464ad0fa213026d99680aff461757fc80ae4486c95eb65',
}
SOURCE_XML = '913f111af0bc9eb796b396789900c409d001d0cf3f7d71f7264c1ebbcd82b576'
TARGET = r'levels\gta5\destruction\interior\des_vaultdoor.rpf'
HEADER = """<?xml version="1.0" encoding="UTF-8"?>
<package version="2.2" id="{249740B5-0423-4E51-BD88-2E08ED087A59}" target="Five">
  <metadata>
    <name>BlackWhite Ground Break | GTA V Legacy</name>
    <version><major>1</major><minor>0</minor><tag>BW59</tag></version>
    <author><displayName>BlackWhite | Models from JulioNIB V2.2</displayName></author>
    <description><![CDATA[Four ground models for hard landings and ground punches. Select the mods folder.]]></description>
    <largeDescription displayName="Installation"><![CDATA[Use the mods folder. Back up mods/x64c.rpf before installing. Only the four ground drawables and their archetypes are updated. Install the BlackWhite plugin separately.]]></largeDescription>
  </metadata>
  <colors>
    <headerBackground useBlackTextColor="False">$FF151C26</headerBackground>
    <iconBackground>$FF151C26</iconBackground>
  </colors>
  <content/>
</package>"""


def assets(source):
    xml = source.read('assembly.xml')
    if hashlib.sha256(xml).hexdigest() != SOURCE_XML:
        raise ValueError('Expected the Superman V2.2 Legacy installer manifest')
    src = ET.fromstring(xml)
    content = ET.Element('content')
    outer = ET.SubElement(content, 'archive', path='x64c.rpf', createIfNotExist='False', type='RPF7')
    inner = ET.SubElement(outer, 'archive', path=TARGET, createIfNotExist='False', type='RPF7')
    entries = {'icon.png': Path(__file__).with_name('ground_icon.png').read_bytes()}
    for name, digest in MODELS.items():
        filename = name + '.ydr'
        data = source.read('content\\props_OIV\\content\\' + filename)
        if data[:4] != b'RSC7' or hashlib.sha256(data).hexdigest() != digest:
            raise ValueError('Unexpected drawable: ' + filename)
        entries['content/' + filename] = data
        ET.SubElement(inner, 'add', source=filename).text = filename
    # Match the source RPF and registration records without forwarding any other actions.
    pso = ET.SubElement(inner, 'pso', path='des_vaultdoor.ytyp')
    for name in MODELS:
        ET.SubElement(pso, 'remove', xpath=f"/CMapTypes/archetypes/Item/name[text()='{name}']/..")
    for name in MODELS:
        item, = (i for i in src.findall('.//pso/add/Item') if i.findtext('name') == name)
        if item.findtext('assetName') != name or item.findtext('assetType') != 'ASSET_TYPE_DRAWABLE':
            raise ValueError('Unexpected archetype: ' + name)
        ET.SubElement(pso, 'add', xpath='/CMapTypes/archetypes', append='Last').append(item)
    ET.indent(content, space='  ', level=1)
    body = ET.tostring(content, encoding='unicode', short_empty_elements=False)
    entries['assembly.xml'] = HEADER.replace('<content/>', body).encode('utf-8')
    ET.fromstring(entries['assembly.xml'])
    return entries


def build(path, output):
    if path.resolve() == output.resolve() or output.suffix.lower() != '.oiv':
        raise ValueError('Choose a separate output .oiv file')
    with ZipFile(path) as archive:
        if 'assembly.xml' in archive.namelist():
            files = assets(archive)
        else:
            with ZipFile(BytesIO(archive.read('1 - Superman V2.2.oiv'))) as oiv:
                files = assets(oiv)
    with ZipFile(output, 'w') as archive:
        for name, data in files.items():
            archive.writestr(ZipInfo(name), data, compress_type=ZIP_DEFLATED, compresslevel=9)
    with ZipFile(output) as archive:
        if archive.namelist() != list(files) or any(archive.read(k) != v for k, v in files.items()):
            raise ValueError('Output package verification failed')
    print(hashlib.sha256(output.read_bytes()).hexdigest(), output)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path, nargs='?', default=Path('BlackWhite-GroundBreak.oiv'))
    args = parser.parse_args()
    build(args.source, args.output)
