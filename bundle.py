#!/usr/bin/env python3
"""Create a portable file, with zero network requests, from the static site."""
import base64
import json
import sys
import zipfile
from pathlib import Path

root = Path(__file__).resolve().parent
out = Path(sys.argv[1]) if len(sys.argv) > 1 else root / 'build'
out.mkdir(parents=True, exist_ok=True)
dist = root / 'dist'
encode = lambda name: base64.b64encode((dist / name).read_bytes()).decode('ascii')
data = {name: encode(name) for name in ('os.wasm','wednesday.m4a','wednesday.mp3')}
images = {n: 'data:image/webp;base64,' + encode(n + '.webp') for n in ('dude0','dude1','dude2','meadow')}
page = (dist / 'index.html').read_text(encoding='utf-8')
style = (dist / 'style.css').read_text(encoding='utf-8')
for name in images:
    style = style.replace('url('+name+'.webp)', 'var(--img-'+name+')')
page = page.replace('<link rel="icon" href="dude0.webp">', '<link rel="icon" href="data:,">')
page = page.replace('<link rel="stylesheet" href="style.css">', '<style>'+style+'</style>')
code = ('window.bundle='+json.dumps(data)+';\nwindow.pictures='+json.dumps(images)+';\n'
        'for(const [k,v] of Object.entries(window.pictures))document.documentElement.style.setProperty("--img-"+k,"url("+v+")");\n')
page = page.replace('<script src="icons.js"></script>', '<script>'+code+'</script>\n<script>'+
                    (dist / 'icons.js').read_text(encoding='utf-8')+'</script>')
page = page.replace('<script src="host.js"></script>', '<script>'+
                    (dist / 'host.js').read_text(encoding='utf-8')+'</script>')
assert '<script src=' not in page and 'url(dude' not in page
portable = out / 'WednesdayOS.html'
portable.write_text(page, encoding='utf-8')
print(portable, portable.stat().st_size)
with zipfile.ZipFile(out / 'WednesdayOS.zip','w',zipfile.ZIP_DEFLATED,compresslevel=9) as z:
    for name in ['.github/workflows/pages.yml','.gitignore','README.md','os.c','show.h','games.h','apps.h','test.mjs','build.sh','bundle.py']:
        z.write(root / name,name)
    for f in sorted(dist.iterdir()):
        if f.is_file() and f.name!='portable.html':
            z.write(f,'dist/'+f.name)
    z.write(portable,portable.name)
with zipfile.ZipFile(out / 'WednesdayOS.zip') as z:
    assert z.testzip() is None
print('Zip archive checked.')
