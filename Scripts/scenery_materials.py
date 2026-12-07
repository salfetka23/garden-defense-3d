"""Deterministic packed bark, leaf and plaster texture; animated scenery shader."""
import unreal, math, os, struct, random
root='/Game/Garden/Art'
out=os.path.join(unreal.Paths.project_saved_dir(),'GeneratedScenery')
os.makedirs(out,exist_ok=True)
n=2048
rng=random.Random(413)
pixels=bytearray()
for y in range(n):
    for x in range(n):
        u=x/n*math.tau;v=y/n*math.tau
        grain=math.sin(u*19+math.sin(v*3)*1.4+math.sin(u*3))
        fiber=math.sin(u*139+math.sin(v*7)*2.1)
        pores=max(0,math.sin(u*211+v*79)*math.sin(v*193-u*31))**8
        bark=.70+.14*grain+.07*math.sin(u*47+math.sin(v*2))+.045*fiber-.08*pores
        veins=abs(math.sin(u*43+math.sin(v*5)*2))**18
        leaf=.79+.10*math.sin(u*13+math.sin(v*9))*math.sin(v*17)+.04*math.cos(u*31+v*23)-.075*veins
        plaster=.85+rng.uniform(-.045,.045)+.035*math.sin(u*7)*math.cos(v*5)-.10*pores
        pixels.extend((int(plaster*255),int(leaf*255),int(bark*255),255))
path=os.path.join(out,'T_SceneryDetail.tga')
with open(path,'wb') as f:
    f.write(struct.pack('<BBBHHBHHHHBB',0,0,2,0,0,0,0,0,n,n,32,0x28));f.write(pixels)
assets=unreal.AssetToolsHelpers.get_asset_tools()
task=unreal.AssetImportTask()
for k,v in dict(filename=path,destination_path=root,destination_name='T_SceneryDetail',automated=True,replace_existing=True,save=True).items():task.set_editor_property(k,v)
assets.import_asset_tasks([task])
texture=unreal.load_asset(root+'/T_SceneryDetail');texture.set_editor_property('srgb',False)
texture.set_editor_property('compression_settings',unreal.TextureCompressionSettings.TC_MASKS)
texture.set_editor_property('lod_bias',0)
unreal.EditorAssetLibrary.save_loaded_asset(texture)
m=unreal.load_asset(root+'/M_Scenery') or assets.create_asset('M_Scenery',root,unreal.Material,unreal.MaterialFactoryNew())
lib=unreal.MaterialEditingLibrary
lib.delete_all_material_expressions(m)
def node(cls):return lib.create_material_expression(m,cls)
def wire(a,out,b,name):assert lib.connect_material_expressions(a,out,b,name)
def custom(code,inputs,typ):
    e=node(unreal.MaterialExpressionCustom)
    e.set_editor_property('code',code);e.set_editor_property('output_type',typ)
    arr=[]
    for name in inputs:
        i=unreal.CustomInput();i.set_editor_property('input_name',name);arr.append(i)
    e.set_editor_property('inputs',arr)
    for name,(source,pin) in inputs.items():wire(source,pin,e,name)
    return e
p=node(unreal.MaterialExpressionWorldPosition)
c=node(unreal.MaterialExpressionVertexColor)
normal=node(unreal.MaterialExpressionVertexNormalWS)
t=node(unreal.MaterialExpressionTime)
uv=custom('float3 w=abs(N); return (w.z>P.z*0+0.6 ? P.xy : (w.x>w.y ? P.yz : P.xz))/110.0;',{'P':(p,''),'N':(normal,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT2)
tex=node(unreal.MaterialExpressionTextureSample);tex.set_editor_property('texture',texture)
tex.set_editor_property('sampler_type',unreal.MaterialSamplerType.SAMPLERTYPE_MASKS);wire(uv,'',tex,'UVs')
base=custom('float leaf=step(C.r*1.2,C.g)*step(C.b*1.4,C.g); float wood=(1-leaf)*step(C.b*1.5,C.r)*step(C.g*1.15,C.r); float d=lerp(lerp(D.b,D.r,wood),D.g,leaf); return C.rgb*(0.65+0.4*d);',{'C':(c,''),'D':(tex,'RGB')},unreal.CustomMaterialOutputType.CMOT_FLOAT3)
assert lib.connect_material_property(base,'',unreal.MaterialProperty.MP_BASE_COLOR)
# Surface-gradient bump in world space; procedural meshes use UV0 for surface parameters.
m.set_editor_property('tangent_space_normal',False)
height=custom('float leaf=step(C.r*1.2,C.g)*step(C.b*1.4,C.g); float wood=(1-leaf)*step(C.b*1.5,C.r)*step(C.g*1.15,C.r); return lerp(lerp(D.b*.12,D.r*.38,wood),D.g*.08,leaf);',{'C':(c,''),'D':(tex,'RGB')},unreal.CustomMaterialOutputType.CMOT_FLOAT1)
bump=custom('float3 dx=ddx(P),dy=ddy(P); float3 a=cross(dy,N),b=cross(N,dx); float det=dot(dx,a); float3 grad=sign(det)*(ddx(H)*a+ddy(H)*b); return normalize(abs(det)*N-grad+N*1e-8);',{'P':(p,''),'N':(normal,''),'H':(height,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT3)
assert lib.connect_material_property(bump,'',unreal.MaterialProperty.MP_NORMAL)
wind=custom('float mask=step(C.r*1.2,C.g)*step(C.b*1.4,C.g)*smoothstep(110,180,P.z); float s=sin(T*1.3+P.x*.012+P.y*.009); return float3(s*1.8,cos(T*.9+P.x*.01)*.9,0)*mask;',{'P':(p,''),'C':(c,''),'T':(t,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT3)
assert lib.connect_material_property(wind,'',unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET)
surface=node(unreal.MaterialExpressionTextureCoordinate)
rough=custom('return clamp(U.x+(D.b-.85)*.3+(D.r-.7)*.12,.22,.96);',{'U':(surface,''),'D':(tex,'RGB')},unreal.CustomMaterialOutputType.CMOT_FLOAT1)
lib.connect_material_property(rough,'',unreal.MaterialProperty.MP_ROUGHNESS)
metal=custom('return saturate(U.y);',{'U':(surface,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT1)
lib.connect_material_property(metal,'',unreal.MaterialProperty.MP_METALLIC)
fill=custom('float leaf=step(C.r*1.2,C.g)*step(C.b*1.4,C.g); return C.rgb*leaf*.035;',{'C':(c,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT3)
lib.connect_material_property(fill,'',unreal.MaterialProperty.MP_EMISSIVE_COLOR)
# Transmission is restricted to green foliage; bark and masonry retain zero subsurface colour.
m.set_editor_property('shading_model',unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE)
m.set_editor_property('two_sided',True)
transmission=custom('float leaf=step(C.r*1.2,C.g)*step(C.b*1.4,C.g); return C.rgb*leaf*.45;',{'C':(c,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT3)
lib.connect_material_property(transmission,'',unreal.MaterialProperty.MP_SUBSURFACE_COLOR)
opacity=custom('float leaf=step(C.r*1.2,C.g)*step(C.b*1.4,C.g); return lerp(1.0,.65,leaf);',{'C':(c,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT1)
lib.connect_material_property(opacity,'',unreal.MaterialProperty.MP_OPACITY)
lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m)
unreal.log('SCENERY_MATERIAL_READY')

