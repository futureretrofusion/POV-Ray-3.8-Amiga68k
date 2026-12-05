#!/usr/bin/env python3
import sys, os, shutil, subprocess as sp, concurrent.futures
from pathlib import Path
root=Path(__file__).resolve().parent
src=Path(sys.argv[1]).resolve()
cpp=Path(sys.argv[2]).resolve()
cc=cpp.with_name('m68k-amigaos-gcc')
out=root/'build'; out.mkdir(exist_ok=True)
prefix=Path(sys.argv[3]).resolve()
assert (prefix/'lib/libjpeg.a').is_file() and (prefix/'lib/libtiff.a').is_file()
# Apply to a clean, exact upstream checkout; fail if already patched.
for patch in sorted((root/'patches').glob('*.patch')):
    sp.run(['patch','--batch','--forward','-p1','-i',str(patch)],cwd=src,check=True)
os.environ['PATH']=str(cpp.parent)+':'+os.environ['PATH']
flags=['-m68060','-mhard-float','-mtune=68060','-std=gnu++11','-O2','-pthread','-DHAVE_CONFIG_H','-DOPENEXR_MISSING','-DBUILT_BY="FRF Amiga port"','-I'+str(root/'amiga-config'),'-I'+str(prefix/'include')]
flags+=['-I'+str(src/x) for x in ['source','platform/unix','libraries/boost','vfe','vfe/unix','unix']]
def compile(rel):
    obj=out/(rel.replace('/','_')+'.o')
    sp.run([str(cpp),*flags,'-c',str(src/rel),'-o',str(obj)],check=True)
    return obj
with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
    objects=list(pool.map(compile,(root/'sources.txt').read_text().splitlines()))
rtg=out/'frf_rtg.o'
sp.run([str(cc),'-m68060','-mhard-float','-mtune=68060','-O2','-c',str(root/'amiga/povray_rtg.c'),'-o',str(rtg)],check=True)
sp.run([str(cpp),'-m68060','-mhard-float','-mtune=68060','-pthread','-o',str(out/'POVRay.68k'),*map(str,objects),str(rtg),str(prefix/'lib/libtiff.a'),str(prefix/'lib/libjpeg.a'),'-lpng','-lz','-lm'],check=True)
for source,name,extra in [('povray_gui.c','POV-GUI',[]),('rtg_preview_test.c','RTG-Test',[str(rtg)])]:
    sp.run([str(cc),'-m68020','-O2',str(root/'amiga'/source),*extra,'-o',str(out/name)],check=True)
