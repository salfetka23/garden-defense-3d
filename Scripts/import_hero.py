import unreal,os,json
root=unreal.Paths.project_dir();assets=unreal.AssetToolsHelpers.get_asset_tools()
report=[]
for name,source in [('Oak','TreeYoni/source/oak 01.fbx'),('Cottage','Cottage/source/IGN_Diorama_House.glb')]:
    task=unreal.AssetImportTask()
    for k,v in dict(filename=os.path.join(root,'Imports',source),destination_path='/Game/Garden/Hero/'+name,destination_name='SM_'+name,automated=True,replace_existing=True,save=True).items():task.set_editor_property(k,v)
    if name=='Oak':
        options=unreal.FbxImportUI()
        for k,v in dict(import_mesh=True,import_as_skeletal=False,mesh_type_to_import=unreal.FBXImportType.FBXIT_STATIC_MESH,automated_import_should_detect_type=False,import_materials=True,import_textures=True).items():options.set_editor_property(k,v)
        options.static_mesh_import_data.set_editor_property('combine_meshes',True)
        options.static_mesh_import_data.set_editor_property('auto_generate_collision',False)
        task.set_editor_property('options',options)
    assets.import_asset_tasks([task])
    for path in task.get_editor_property('imported_object_paths'):
        obj=unreal.load_asset(path)
        if isinstance(obj,unreal.StaticMesh):
            b=obj.get_bounds();report.append(dict(path=path,slots=[dict(name=str(m.material_slot_name),material=m.material_interface.get_path_name() if m.material_interface else '') for m in obj.static_materials],origin=[b.origin.x,b.origin.y,b.origin.z],extent=[b.box_extent.x,b.box_extent.y,b.box_extent.z]))
with open(os.path.join(root,'Saved/hero-import.json'),'w') as f:json.dump(report,f,indent=2)
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
unreal.log('GARDEN_HERO_IMPORTED '+str(len(report)))
