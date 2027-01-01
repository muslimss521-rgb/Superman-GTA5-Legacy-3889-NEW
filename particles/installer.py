"""Package only the generated resource for OpenIV's mods folder."""
from pathlib import Path
import xml.etree.ElementTree as ET
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

MANIFEST = r"""<?xml version="1.0" encoding="UTF-8"?>
<package version="2.2" id="{51AA9144-7C94-48A4-BD00-3A3CAD2D9CAA}" target="Five">
  <metadata>
    <name>BlackWhite | Flight and impact particles</name>
    <version><major>1</major><minor>0</minor><tag>BW67</tag></version>
    <author><displayName>BlackWhite</displayName></author>
    <description><![CDATA[Original flight and impact effects for GTA V Legacy. Choose the mods folder.]]></description>
    <largeDescription displayName="Installation"><![CDATA[Back up mods/x64c.rpf before installing. This package replaces only blackwhitefx.ypt. Install BlackWhite.asi BW67 separately.]]></largeDescription>
  </metadata>
  <colors>
    <headerBackground useBlackTextColor="False">$FF151C26</headerBackground>
    <iconBackground>$FF151C26</iconBackground>
  </colors>
  <content>
    <archive path="x64c.rpf" createIfNotExist="False" type="RPF7">
      <archive path="levels\gta5\destruction\interior\des_vaultdoor.rpf" createIfNotExist="False" type="RPF7">
        <add source="blackwhitefx.ypt">blackwhitefx.ypt</add>
      </archive>
    </archive>
  </content>
</package>"""


def package():
    out = Path('dist/ptfx')
    data = (out/'blackwhitefx.ypt').read_bytes()
    if data[:4] != b'RSC7':
        raise ValueError('Missing Legacy particle dictionary')
    files = {'assembly.xml': MANIFEST.encode('utf-8'),
             'icon.png': Path('buildtools/ground_icon.png').read_bytes(),
             'content/blackwhitefx.ypt': data}
    path = out/'BlackWhite-FX.oiv'
    with ZipFile(path, 'w') as archive:
        for name, payload in files.items():
            archive.writestr(ZipInfo(name), payload, compress_type=ZIP_DEFLATED)
    with ZipFile(path) as archive:
        assert set(archive.namelist()) == set(files)
        assert all(archive.read(k) == v for k, v in files.items())
        root = ET.fromstring(archive.read('assembly.xml'))
        actions = root.findall('content/archive/archive/*')
        assert len(actions) == 1 and actions[0].tag == 'add'
        assert actions[0].text == actions[0].get('source') == 'blackwhitefx.ypt'


if __name__ == '__main__':
    package()
