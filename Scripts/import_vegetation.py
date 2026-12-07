"""Textured CC BY vegetation. Sources are recorded in THIRD_PARTY_MODELS.md."""
import unreal, os, json
root=unreal.Paths.project_dir();assets=unreal.AssetToolsHelpers.get_asset_tools();lib=unreal.MaterialEditingLibrary
folder='/Game/Garden/Vegetation'
def texture(group,file,normal=False,linear=False):
    name='T_'+group+'_'+os.path.splitext(file)[0]
    source='TreesWillness' if group=='Tree' else 'BushLOLIPOP'
    task=unreal.AssetImportTask()
    for k,v in dict(filename=os.path.join(root,'Imports',source,'textures',file),destination_path=folder,destination_name=name,automated=True,replace_existing=True,save=True).items():task.set_editor_property(k,v)
    assets.import_asset_tasks([task]);tex=unreal.load_asset(folder+'/'+name);assert tex
    tex.set_editor_property('srgb',not(normal or linear))
    if normal or linear:tex.set_editor_property('compression_settings',unreal.TextureCompressionSettings.TC_NORMALMAP if normal else unreal.TextureCompressionSettings.TC_MASKS)
    tex.set_editor_property('lod_bias',0);unreal.EditorAssetLibrary.save_loaded_asset(tex);return tex
def material(name,color,normal,rough,foliage,tree=False):
    m=unreal.load_asset(folder+'/M_'+name) or assets.create_asset('M_'+name,folder,unreal.Material,unreal.MaterialFactoryNew())
    lib.delete_all_material_expressions(m)
    m.set_editor_property('two_sided',foliage)
    m.set_editor_property('blend_mode',unreal.BlendMode.BLEND_MASKED if foliage else unreal.BlendMode.BLEND_OPAQUE)
    m.set_editor_property('shading_model',unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE if foliage else unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
    def node(cls):return lib.create_material_expression(m,cls)
    def custom(code,inputs,typ=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
        e=node(unreal.MaterialExpressionCustom);e.set_editor_property('code',code);e.set_editor_property('output_type',typ)
        arr=[]
        for name in inputs:
            i=unreal.CustomInput();i.set_editor_property('input_name',name);arr.append(i)
        e.set_editor_property('inputs',arr)
        for name,(src,pin) in inputs.items():assert lib.connect_material_expressions(src,pin,e,name)
        return e
    def sample(tex,sampler):
        e=node(unreal.MaterialExpressionTextureSample);e.set_editor_property('texture',tex);e.set_editor_property('sampler_type',sampler);return e
    c=sample(color,unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    n=sample(normal,unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    r=sample(rough,unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)
    uv=node(unreal.MaterialExpressionTextureCoordinate);p=node(unreal.MaterialExpressionWorldPosition);t=node(unreal.MaterialExpressionTime);v=node(unreal.MaterialExpressionVertexColor)
    # Tree atlas uses U>.66 for leaves; bark remains non-transmissive and rigid.
    mask=custom('return step(.66,U.x);' if tree else ('return saturate(V.g);' if foliage else 'return 0;'),{'U':(uv,''),'V':(v,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT1)
    col=custom('return C*lerp(float3(.86,.9,.94),float3(.95,1.12,1.03),M);',{'C':(c,'RGB'),'M':(mask,'')})
    lib.connect_material_property(col,'',unreal.MaterialProperty.MP_BASE_COLOR)
    flat=custom('return normalize(float3(N.xy*.55,N.z));',{'N':(n,'RGB')});lib.connect_material_property(flat,'',unreal.MaterialProperty.MP_NORMAL)
    lib.connect_material_property(r,'R',unreal.MaterialProperty.MP_ROUGHNESS)
    if foliage:
        lib.connect_material_property(c,'A',unreal.MaterialProperty.MP_OPACITY_MASK)
        sub=custom('return C*M*.35;',{'C':(col,''),'M':(mask,'')});lib.connect_material_property(sub,'',unreal.MaterialProperty.MP_SUBSURFACE_COLOR)
        wind=custom('float s=sin(T*1.3+P.x*.012+P.y*.009);return float3(s*2.4,cos(T*.9+P.x*.01)*1.2,0)*M;',{'P':(p,''),'T':(t,''),'M':(mask,'')});lib.connect_material_property(wind,'',unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET)
    lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m);return m
tree=material('Tree',texture('Tree','tree_LowPoly_Material_BaseColor.png'),texture('Tree','tree_LowPoly_Material_Normal.png',True),texture('Tree','Roughness.png',linear=True),True,True)
bush=material('BushLeaf',texture('Bush','Brunch_clusters_RGBA.png'),texture('Bush','Brunch_clusters_Normal.png',True),texture('Bush','Brunch_clusters_Roughness.png',linear=True),True)
bark=material('BushBark',texture('Bush','Bush_bark_basecolor.png'),texture('Bush','Bush_bark_normal.png',True),texture('Bush','Bush_bark_roughness.png',linear=True),False)
report=[]
for group,source in [('Trees','TreesWillness/source/stylized_tree_pack.fbx'),('Bushes','BushLOLIPOP/source/Bush models pack.fbx')]:
    task=unreal.AssetImportTask();options=unreal.FbxImportUI()
    for k,val in dict(import_mesh=True,import_as_skeletal=False,mesh_type_to_import=unreal.FBXImportType.FBXIT_STATIC_MESH,automated_import_should_detect_type=False,import_materials=False,import_textures=False).items():options.set_editor_property(k,val)
    options.static_mesh_import_data.set_editor_property('combine_meshes',False);options.static_mesh_import_data.set_editor_property('auto_generate_collision',False)
    options.static_mesh_import_data.set_editor_property('vertex_color_import_option',unreal.VertexColorImportOption.REPLACE)
    for k,val in dict(filename=os.path.join(root,'Imports',source),destination_path=folder+'/'+group,automated=True,replace_existing=True,save=True,options=options).items():task.set_editor_property(k,val)
    assets.import_asset_tasks([task])
    for path in task.get_editor_property('imported_object_paths'):
        mesh=unreal.load_asset(path)
        if not isinstance(mesh,unreal.StaticMesh):continue
        slots=[str(s.material_slot_name) for s in mesh.static_materials]
        for i,slot in enumerate(slots):mesh.set_material(i,tree if group=='Trees' else bark if 'bark' in slot.lower() else bush)
        unreal.EditorAssetLibrary.save_loaded_asset(mesh);b=mesh.get_bounds()
        report.append(dict(path=path,slots=slots,origin=[b.origin.x,b.origin.y,b.origin.z],extent=[b.box_extent.x,b.box_extent.y,b.box_extent.z]))
with open(os.path.join(root,'Saved/vegetation-import.json'),'w') as f:json.dump(report,f,indent=2)
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
unreal.log('GARDEN_VEGETATION_IMPORTED '+str(len(report)))
