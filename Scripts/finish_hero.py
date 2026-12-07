import unreal,os
root=unreal.Paths.project_dir();assets=unreal.AssetToolsHelpers.get_asset_tools();lib=unreal.MaterialEditingLibrary
folder='/Game/Garden/Hero/Oak'
task=unreal.AssetImportTask()
for k,v in dict(filename=os.path.join(root,'Imports/TreeYoni/textures/leaf01.png'),destination_path=folder,destination_name='T_OakLeaves',automated=True,replace_existing=True,save=True).items():task.set_editor_property(k,v)
assets.import_asset_tasks([task]);tex=unreal.load_asset(folder+'/T_OakLeaves');assert tex
tex.set_editor_property('srgb',True);unreal.EditorAssetLibrary.save_loaded_asset(tex)
for name,leaf in [('leafes_Mat_001',True),('trunk_Mat_001',False)]:
    material_name='M_Final_'+name
    m=unreal.load_asset(folder+'/'+material_name) or assets.create_asset(material_name,folder,unreal.Material,unreal.MaterialFactoryNew())
    lib.delete_all_material_expressions(m)
    m.set_editor_property('two_sided',leaf)
    m.set_editor_property('blend_mode',unreal.BlendMode.BLEND_MASKED if leaf else unreal.BlendMode.BLEND_OPAQUE)
    m.set_editor_property('shading_model',unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE if leaf else unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
    def node(c):return lib.create_material_expression(m,c)
    def custom(code,inputs,typ=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
        e=node(unreal.MaterialExpressionCustom);e.set_editor_property('code',code);e.set_editor_property('output_type',typ)
        arr=[]
        for key in inputs:
            i=unreal.CustomInput();i.set_editor_property('input_name',key);arr.append(i)
        e.set_editor_property('inputs',arr)
        for key,(src,pin) in inputs.items():lib.connect_material_expressions(src,pin,e,key)
        return e
    p=node(unreal.MaterialExpressionWorldPosition)
    if leaf:
        c=node(unreal.MaterialExpressionTextureSample);c.set_editor_property('texture',tex)
        green=custom('return lerp(float3(.025,.10,.009),float3(.12,.32,.025),saturate(C.r*.6+.2+.2*sin(P.x*.11+P.y*.08)));',{'C':(c,'RGB'),'P':(p,'')});lib.connect_material_property(green,'',unreal.MaterialProperty.MP_BASE_COLOR)
        lib.connect_material_property(c,'R',unreal.MaterialProperty.MP_OPACITY_MASK)
        sub=custom('return C*.45;',{'C':(green,'')});lib.connect_material_property(sub,'',unreal.MaterialProperty.MP_SUBSURFACE_COLOR)
        t=node(unreal.MaterialExpressionTime)
        w=custom('return float3(sin(P.x*.013+P.y*.011+T*1.1)*1.8,cos(T*.8+P.y*.02),0);',{'P':(p,''),'T':(t,'')});lib.connect_material_property(w,'',unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET)
    else:
        c=custom('float grain=.5+.5*sin(P.z*.05+sin(P.x*.15+P.y*.11)*2);return lerp(float3(.12,.055,.024),float3(.25,.13,.055),grain);',{'P':(p,'')});lib.connect_material_property(c,'',unreal.MaterialProperty.MP_BASE_COLOR)
    r=node(unreal.MaterialExpressionConstant);r.set_editor_property('r',.78 if leaf else .92);lib.connect_material_property(r,'',unreal.MaterialProperty.MP_ROUGHNESS)
    lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m)
    mesh=unreal.load_asset(folder+'/SM_Oak');mesh.set_material(0 if leaf else 1,m);unreal.EditorAssetLibrary.save_loaded_asset(mesh)
# Imported GLB materials can otherwise retain glossy defaults despite painted wood.
folder='/Game/Garden/Hero/Cottage/IGN_Diorama_House/Materials'
m=unreal.load_asset(folder+'/M_FinalHouse') or assets.create_asset('M_FinalHouse',folder,unreal.Material,unreal.MaterialFactoryNew())
lib.delete_all_material_expressions(m)
color=unreal.load_asset('/Game/Garden/Hero/Cottage/IGN_Diorama_House/Textures/House_texture_Color');assert color
e=lib.create_material_expression(m,unreal.MaterialExpressionTextureSample);e.set_editor_property('texture',color)
lib.connect_material_property(e,'RGB',unreal.MaterialProperty.MP_BASE_COLOR)
r=lib.create_material_expression(m,unreal.MaterialExpressionConstant);r.set_editor_property('r',.82)
lib.connect_material_property(r,'',unreal.MaterialProperty.MP_ROUGHNESS)
lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m)
for path in unreal.EditorAssetLibrary.list_assets('/Game/Garden/Hero/Cottage/IGN_Diorama_House/StaticMeshes'):
    mesh=unreal.load_asset(path)
    if isinstance(mesh,unreal.StaticMesh):
        for i,s in enumerate(mesh.static_materials):
            if str(s.material_slot_name)=='House_material':mesh.set_material(i,m)
        unreal.EditorAssetLibrary.save_loaded_asset(mesh)
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
unreal.log('GARDEN_HERO_MATERIALS_READY')

