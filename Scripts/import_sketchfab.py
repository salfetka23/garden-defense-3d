import unreal, os, json
root=unreal.Paths.project_dir()
assets=unreal.AssetToolsHelpers.get_asset_tools()
report=[]
for name,relative in [('Sunflower','Imports/Sunflower/Source/Sunflower/normalized.obj'),('Peashooter','Imports/Peashooter/Source/Peashooter/normalized.obj'),('Zombie','Imports/Zombie/Extracted/source/BucketHead.fbx')]:
    filename=os.path.join(root,relative)
    task=unreal.AssetImportTask()
    options=unreal.FbxImportUI()
    options.set_editor_property('import_mesh',True)
    options.set_editor_property('import_as_skeletal',False)
    options.set_editor_property('mesh_type_to_import',unreal.FBXImportType.FBXIT_STATIC_MESH)
    options.set_editor_property('automated_import_should_detect_type',False)
    options.set_editor_property('import_materials',True)
    options.set_editor_property('import_textures',True)
    options.static_mesh_import_data.set_editor_property('combine_meshes',True)
    options.static_mesh_import_data.set_editor_property('auto_generate_collision',False)
    for k,v in dict(filename=filename,destination_path='/Game/Garden/Imported/'+name,destination_name='SM_'+name,automated=True,replace_existing=True,save=True,options=options).items():task.set_editor_property(k,v)
    assets.import_asset_tasks([task])
    paths=task.get_editor_property('imported_object_paths')
    unreal.log('GARDEN_IMPORT '+name+' '+str(paths))
    for path in paths:
        asset=unreal.load_asset(path)
        if isinstance(asset,unreal.StaticMesh):
            b=asset.get_bounds()
            report.append(dict(name=name,path=path,origin=str(b.origin),extent=str(b.box_extent),materials=[str(m.material_slot_name) for m in asset.static_materials]))
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
with open(os.path.join(root,'Saved','import-report.json'),'w') as f:json.dump(report,f,indent=2)
