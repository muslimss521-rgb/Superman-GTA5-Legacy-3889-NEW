"""Read the RSC7 clip map, including chained buckets, for the supplied YCD."""
import struct
import zlib
from pathlib import Path

def joaat(name):
    h = 0
    for byte in name.lower().encode('ascii'):
        h = (h + byte)*1025 & 0xffffffff
        h ^= h >> 6
    h = h*9 & 0xffffffff
    return ((h ^ (h >> 11))*32769) & 0xffffffff

def clips(asset):
    data = asset.read_bytes()
    if data[:8] != b'RSC7.\0\0\0':
        raise ValueError('Expected RSC7 v46')
    buf=zlib.decompress(data[16:],-15)
    def ptr(offset):
        v=struct.unpack_from('<Q',buf,offset)[0]
        if v==0:return 0
        if not 0x50000000<=v<0x50000000+len(buf):raise ValueError('Invalid pointer')
        return v-0x50000000
    table=ptr(40)
    slots,total=struct.unpack_from('<HH',buf,48)
    seen=set()
    result={}
    for i in range(slots):
        entry=ptr(table+i*8)
        while entry:
            if entry in seen:raise ValueError('Invalid clip map')
            seen.add(entry)
            key=struct.unpack_from('<I',buf,entry)[0]
            clip=ptr(entry+8)
            start=ptr(clip+24)
            name=buf[start:buf.index(b'\0',start)].decode('ascii').removeprefix('pack:/').removesuffix('.clip')
            if key!=joaat(name) or key%slots!=i:raise ValueError((name,hex(key),hex(joaat(name)),i))
            anim=ptr(clip+80)
            frames=struct.unpack_from('<H',buf,anim+20)[0]
            lo,hi,rate=struct.unpack_from('<fff',buf,clip+88)
            if frames<2 or hi<=lo or rate<=0:raise ValueError(name)
            result[name]=(frames,round((hi-lo)*1000/rate))
            entry=ptr(entry+16)
    if len(result)!=total:raise ValueError('Clip count mismatch')
    return result

if __name__=='__main__':
    for name,(frames,ms) in sorted(clips(Path(__file__).resolve().parents[1]/'anims/gtaxdev@flight.ycd').items()):
        print(name,frames,ms)
