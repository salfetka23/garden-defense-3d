import unreal, os, math, wave, struct
assets = unreal.AssetToolsHelpers.get_asset_tools()
folder = "/Game/Garden/Art"
material = unreal.load_asset(folder + "/M_Voxel")
if not material:
    material = assets.create_asset("M_Voxel", folder, unreal.Material, unreal.MaterialFactoryNew())
    vertex = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionVertexColor, -250, 0)
    assert unreal.MaterialEditingLibrary.connect_material_property(vertex, "", unreal.MaterialProperty.MP_BASE_COLOR)
    rough = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionConstant, -250, 180)
    rough.set_editor_property("r", 0.88)
    unreal.MaterialEditingLibrary.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    unreal.MaterialEditingLibrary.recompile_material(material)
# A small ambient contribution keeps block faces readable without expensive GI.
unreal.MaterialEditingLibrary.delete_all_material_expressions(material)
vertex = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionVertexColor, -400, 0)
assert unreal.MaterialEditingLibrary.connect_material_property(vertex, "", unreal.MaterialProperty.MP_BASE_COLOR)
ambient = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionMultiply, -180, 100)
ambient.set_editor_property("const_b", 0.045)
assert unreal.MaterialEditingLibrary.connect_material_expressions(vertex, "", ambient, "A")
assert unreal.MaterialEditingLibrary.connect_material_property(ambient, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
surface = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionTextureCoordinate, -400, 300)
for channel, prop in [("r", unreal.MaterialProperty.MP_ROUGHNESS), ("g", unreal.MaterialProperty.MP_METALLIC)]:
    mask = unreal.MaterialEditingLibrary.create_material_expression(material, unreal.MaterialExpressionComponentMask, -180, 300 if channel == "r" else 420)
    for component in ("r", "g", "b", "a"):
        mask.set_editor_property(component, component == channel)
    assert unreal.MaterialEditingLibrary.connect_material_expressions(surface, "", mask, "")
    assert unreal.MaterialEditingLibrary.connect_material_property(mask, "", prop)
material.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
unreal.MaterialEditingLibrary.recompile_material(material)
unreal.EditorAssetLibrary.save_loaded_asset(material)
energy = unreal.load_asset(folder + "/M_Energy")
if not energy:
    energy = assets.create_asset("M_Energy", folder, unreal.Material, unreal.MaterialFactoryNew())
unreal.MaterialEditingLibrary.delete_all_material_expressions(energy)
energy.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
color = unreal.MaterialEditingLibrary.create_material_expression(energy, unreal.MaterialExpressionVertexColor, -400, 0)
glow = unreal.MaterialEditingLibrary.create_material_expression(energy, unreal.MaterialExpressionMultiply, -180, 0)
glow.set_editor_property("const_b", 3.5)
assert unreal.MaterialEditingLibrary.connect_material_expressions(color, "", glow, "A")
assert unreal.MaterialEditingLibrary.connect_material_property(glow, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
unreal.MaterialEditingLibrary.recompile_material(energy)
unreal.EditorAssetLibrary.save_loaded_asset(energy)
import random
# Deterministic, seamless ground maps. UVs are world-aligned in centimetres.
n = 512
rng = random.Random(8127)
height = [0.0] * (n*n)
for y in range(n):
    for x in range(n):
        height[y*n+x] = .35 + .09*math.sin(x*math.tau*3/n)*math.sin(y*math.tau*5/n) + rng.random()*.12
for blade in range(42000):
    x, y = rng.randrange(n), rng.randrange(n)
    length, lean, shade = rng.randrange(3,12), rng.choice([-1,0,1]), rng.uniform(.08,.35)
    for step in range(length):
        index = ((y+step)%n)*n + ((x+step*lean//3)%n)
        height[index] = min(1, height[index]+shade*(1-step/length))
generated = os.path.join(unreal.Paths.project_saved_dir(), "GeneratedGround")
os.makedirs(generated, exist_ok=True)
for name, normal in [("T_GrassDetail",False),("T_GrassNormal",True)]:
    pixels = bytearray()
    for y in range(n):
        for x in range(n):
            if normal:
                dx=(height[y*n+(x+1)%n]-height[y*n+(x-1)%n])*.65
                dy=(height[((y+1)%n)*n+x]-height[((y-1)%n)*n+x])*.65
                inv=1/math.sqrt(1+dx*dx+dy*dy)
                red, green, blue = int(127.5*(1-dx*inv)),int(127.5*(1-dy*inv)),int(127.5*(1+inv))
            else:
                red=green=blue=int(155+100*height[y*n+x])
            pixels.extend((blue,green,red,255))
    path=os.path.join(generated,name+".tga")
    with open(path,"wb") as out:
        out.write(struct.pack("<BBBHHBHHHHBB",0,0,2,0,0,0,0,0,n,n,32,0x28));out.write(pixels)
    task=unreal.AssetImportTask()
    for key,value in {"filename":path,"destination_path":folder,"destination_name":name,"automated":True,"replace_existing":True,"save":True}.items():task.set_editor_property(key,value)
    assets.import_asset_tasks([task])
    tex=unreal.load_asset(folder+"/"+name)
    tex.set_editor_property("srgb",False)
    if normal:tex.set_editor_property("compression_settings",unreal.TextureCompressionSettings.TC_NORMALMAP)
    unreal.EditorAssetLibrary.save_loaded_asset(tex)
grass=unreal.load_asset(folder+"/M_Grass")
if not grass:grass=assets.create_asset("M_Grass",folder,unreal.Material,unreal.MaterialFactoryNew())
unreal.MaterialEditingLibrary.delete_all_material_expressions(grass)
def expr(cls,x,y):return unreal.MaterialEditingLibrary.create_material_expression(grass,cls,x,y)
def wire(a,output,b,input):assert unreal.MaterialEditingLibrary.connect_material_expressions(a,output,b,input)
world=expr(unreal.MaterialExpressionWorldPosition,-900,0)
xy=expr(unreal.MaterialExpressionComponentMask,-700,0)
xy.set_editor_property("r",True);xy.set_editor_property("g",True)
xy.set_editor_property("b",False);xy.set_editor_property("a",False)
wire(world,"",xy,"")
scale=expr(unreal.MaterialExpressionDivide,-550,0);scale.set_editor_property("const_b",220.0);wire(xy,"",scale,"A")
detail=expr(unreal.MaterialExpressionTextureSample,-350,0);detail.set_editor_property("texture",unreal.load_asset(folder+"/T_GrassDetail"))
detail.set_editor_property("sampler_type",unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR);wire(scale,"",detail,"UVs")
vc=expr(unreal.MaterialExpressionVertexColor,-350,-180)
mix=expr(unreal.MaterialExpressionMultiply,-100,0);wire(vc,"",mix,"A");wire(detail,"RGB",mix,"B")
assert unreal.MaterialEditingLibrary.connect_material_property(mix,"",unreal.MaterialProperty.MP_BASE_COLOR)
bump=expr(unreal.MaterialExpressionTextureSample,-350,220);bump.set_editor_property("texture",unreal.load_asset(folder+"/T_GrassNormal"))
bump.set_editor_property("sampler_type",unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL);wire(scale,"",bump,"UVs")
assert unreal.MaterialEditingLibrary.connect_material_property(bump,"RGB",unreal.MaterialProperty.MP_NORMAL)
rough=expr(unreal.MaterialExpressionConstant,-100,350);rough.set_editor_property("r",.94)
assert unreal.MaterialEditingLibrary.connect_material_property(rough,"",unreal.MaterialProperty.MP_ROUGHNESS)
unreal.MaterialEditingLibrary.recompile_material(grass);unreal.EditorAssetLibrary.save_loaded_asset(grass)
import runpy
runpy.run_path(os.path.join(os.path.dirname(__file__), 'grass_wind.py'))
audio_dir = os.path.join(unreal.Paths.project_saved_dir(), "GeneratedAudio")
os.makedirs(audio_dir, exist_ok=True)
sounds = {"Shoot": (0.10, 600, 260), "Hit": (0.12, 190, 65), "Collect": (0.24, 740, 1300),
          "Plant": (0.13, 270, 480), "Explosion": (0.38, 140, 30), "Wave": (0.55, 220, 330), "Win": (0.85, 523, 1046)}
for name, (duration, start, end) in sounds.items():
    filename = os.path.join(audio_dir, name + ".wav")
    rate, phase, data = 22050, 0.0, []
    for i in range(int(rate * duration)):
        t = i / rate
        u = t / duration
        frequency = start + (end - start) * u
        if name == "Win":
            frequency = [523, 659, 784, 1046][min(3, int(u * 4))]
        phase += 2 * math.pi * frequency / rate
        envelope = min(1, t * 90) * (1-u)**2
        value = (math.sin(phase) + 0.2 * math.sin(phase * 2.01)) * envelope * 0.42
        data.append(struct.pack("<h", int(value * 32767)))
    with wave.open(filename, "wb") as stream:
        stream.setnchannels(1)
        stream.setsampwidth(2)
        stream.setframerate(rate)
        stream.writeframes(b"".join(data))
    task = unreal.AssetImportTask()
    for key, value in {"filename": filename, "destination_path": "/Game/Garden/Audio", "destination_name": name,
                       "automated": True, "replace_existing": True, "save": True}.items():
        task.set_editor_property(key, value)
    assets.import_asset_tasks([task])
map_path = "/Game/Garden/Maps/Garden"
if not unreal.EditorAssetLibrary.does_asset_exist(map_path):
    subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    if not subsystem.new_level(map_path):
        raise RuntimeError("Could not create Garden map")
    subsystem.save_current_level()
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
unreal.log("GARDEN_ASSETS_READY")

