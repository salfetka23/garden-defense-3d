from pathlib import Path
for folder,filename,height in [('Sunflower','sunflower_defaultflower_mesh.obj',135),('Peashooter','peashooter.obj',110)]:
    base=Path(__file__).resolve().parents[1]/'Imports'/folder/'Source'/folder
    lines=(base/filename).read_text(encoding='utf-8').splitlines()
    points=[list(map(float,l.split()[1:4])) for l in lines if l.startswith('v ')]
    bottom=min(p[1] for p in points); top=max(p[1] for p in points)
    cx=(min(p[0] for p in points)+max(p[0] for p in points))/2
    cz=(min(p[2] for p in points)+max(p[2] for p in points))/2
    scale=height/(top-bottom)
    output=[]
    for line in lines:
        if line.startswith('v '):
            x,y,z=map(float,line.split()[1:4]);line=f'v {-(x-cx)*scale} {(z-cz)*scale} {(y-bottom)*scale}'
        elif line.startswith('vn '):
            x,y,z=map(float,line.split()[1:4]);line=f'vn {-x} {z} {y}'
        output.append(line)
    (base/'normalized.obj').write_text('\n'.join(output),encoding='utf-8')
