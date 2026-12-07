import unreal,os,pathlib
root=pathlib.Path(unreal.Paths.project_dir())
tools=unreal.AssetToolsHelpers.get_asset_tools()
def texture(path,folder,normal=False):
    name='T_'+path.stem
    task=unreal.AssetImportTask()
    for k,v in dict(filename=str(path),destination_path=folder,destination_name=name,automated=True,replace_existing=True,save=True).items():task.set_editor_property(k,v)
    tools.import_asset_tasks([task]);tex=unreal.load_asset(folder+'/'+name)
    tex.set_editor_property('srgb',not normal)
    if normal:tex.set_editor_property('compression_settings',unreal.TextureCompressionSettings.TC_NORMALMAP)
    unreal.EditorAssetLibrary.save_loaded_asset(tex)
    return tex
def material(name,folder,color,normal=None):
    name='M_Garden_'+name
    path=folder+'/'+name.replace('.','_');m=unreal.load_asset(path)
    if not m:m=tools.create_asset(name.replace('.','_'),folder,unreal.Material,unreal.MaterialFactoryNew())
    unreal.MaterialEditingLibrary.delete_all_material_expressions(m)
    m.set_editor_property('two_sided',True)
    m.set_editor_property('blend_mode',unreal.BlendMode.BLEND_OPAQUE)
    for tex,prop,is_normal in [(color,unreal.MaterialProperty.MP_BASE_COLOR,False),(normal,unreal.MaterialProperty.MP_NORMAL,True)]:
        if not tex:continue
        e=unreal.MaterialEditingLibrary.create_material_expression(m,unreal.MaterialExpressionTextureSample,-300,0 if not is_normal else 180)
        e.set_editor_property('texture',tex)
        if is_normal:e.set_editor_property('sampler_type',unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        unreal.MaterialEditingLibrary.connect_material_property(e,'RGB',prop)
    rough=unreal.MaterialEditingLibrary.create_material_expression(m,unreal.MaterialExpressionConstant,-300,360)
    rough.set_editor_property('r',.25 if 'eye' in name.lower() else .72)
    unreal.MaterialEditingLibrary.connect_material_property(rough,'',unreal.MaterialProperty.MP_ROUGHNESS)
    unreal.MaterialEditingLibrary.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m)
    return m
for name in ['Sunflower','Peashooter']:
    base=root/'Imports'/name/'Source'/name;folder='/Game/Garden/Imported/'+name
    maps={};current=None
    for line in next(base.glob('*.mtl')).read_text().splitlines():
        if line.startswith('newmtl '):current=line[7:]
        if line.startswith('map_Kd '):maps[current]=base/line[7:]
    mesh=unreal.load_asset(folder+'/SM_'+name)
    for i,slot in enumerate(mesh.static_materials):
        path=maps[str(slot.material_slot_name)]
        normal=path.with_name(path.name.replace('_color','_normal').replace('_Color','_Normal'))
        mesh.set_material(i,material(str(slot.material_slot_name),folder,texture(path,folder),texture(normal,folder,True) if normal.exists() else None))
    unreal.EditorAssetLibrary.save_loaded_asset(mesh)
folder='/Game/Garden/Imported/Zombie';base=root/'Imports/Zombie/Extracted/textures'
mesh=unreal.load_asset(folder+'/SM_Zombie')
mapping={'BucketHead_Bucket':'BucketHead_BucketRED.png','Moustache':'Moustache.png','BucketHead':'OfficeWorker.png','OfficeWorker_Burn':'OfficeWorker_Burn.png'}
for i,slot in enumerate(mesh.static_materials):
    name=str(slot.material_slot_name);mesh.set_material(i,material(name,folder,texture(base/mapping[name],folder)))
unreal.EditorAssetLibrary.save_loaded_asset(mesh)
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
unreal.log('GARDEN_IMPORTED_MATERIALS_READY')
