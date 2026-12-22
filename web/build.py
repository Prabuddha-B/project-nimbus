"""Generate browser-only translation units; never edit the desktop sources."""
from pathlib import Path
import json, re, shutil, subprocess, sys

root = Path(__file__).resolve().parents[1]
src = root / 'build' / 'browser-src'
out = root / 'build' / 'browser'
src.mkdir(parents=True, exist_ok=True)
out.mkdir(parents=True, exist_ok=True)
names = []
units = []

def between(text, start, end, replacement):
    i = text.index(start)
    return text[:i] + replacement + text[text.index(end, i):]

for path in sorted(root.iterdir()):
    if path.suffix not in ('.cpp', '.h'):
        continue
    text = path.read_text(encoding='utf-8-sig')
    text = re.sub(r'#include\s*<(?:windows|SOIL2)\.h>', '', text)
    text = re.sub(r'#include\s*<glut\.h>', '#include "Browser.h"', text)
    if path.name == 'main.cpp':
        # The DOM supplies the HUD. JS owns requestAnimationFrame and resizing.
        text = between(text, '// Helper function to draw text', '// Display Method', '')
        text = between(text, '// Show instructions', 'void reshape(', 'web::finish();\n}\n\n')
        text = text[:text.index('// A portable build')]
    if path.name == 'Texture.cpp':
        # Keep the original IDs, load order and sampler settings.
        text = between(text, '    const auto* raw', '    // -------------------- Grass', '')
        text = between(text, '    if (hasExtension', '    glBindTexture(GL_TEXTURE_2D, 0);','')
        def texture(hit):
            name = hit[1]
            if not (root / name).is_file():
                raise FileNotFoundError(name)
            names.append(name)
            return str(len(names))
        text = re.sub(r'(?:loadTexture|SOIL_load_OGL_texture)\("([^"]+)"[^)]*\)', texture, text)
    unit = src / path.name
    unit.write_text(text, encoding='utf8')
    if path.suffix == '.cpp':
        units.append(str(unit))
assert len(names) == 37 and len(set(names)) == 37
(out / 'textures.json').write_text(json.dumps(names), encoding='utf8')
for name in ('index.html', 'player.js'):
    shutil.copy(root / 'web' / name, out / name)
if '--prepare' in sys.argv:
    sys.exit(0)

from PIL import Image
(out / 'Textures').mkdir(exist_ok=True)
for name in names:
    with Image.open(root / name) as image:
        image = image.convert('RGBA' if name.endswith('.png') else 'RGB')
        image.resize((512,512), Image.Resampling.LANCZOS).save(out / name, quality=91)
exports = ['_startGame','_frame','_key','_state','_verts','_vertexBytes',
           '_indices','_indexCount','_batches','_batchCount','_lights','_projection']
subprocess.run(['em++', *units, str(root / 'web' / 'Backend.cpp'), '-I'+str(root/'web'),
                '-I'+str(src), '-std=c++17', '-O3', '--no-entry', '-sMODULARIZE=1',
                '-sEXPORT_NAME=Nimbus', '-sENVIRONMENT=web', '-sALLOW_MEMORY_GROWTH=1',
                '-sINITIAL_MEMORY=67108864', '-sEXPORTED_FUNCTIONS='+json.dumps(exports),
                '-sEXPORTED_RUNTIME_METHODS=["HEAPU8"]',
                '-o', str(out / 'nimbus.js')], check=True)
