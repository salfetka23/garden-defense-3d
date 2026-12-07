"""Import LOLIPOP CC BY 4.0 grass and build masked PBR foliage materials."""
import unreal, os, json
root=unreal.Paths.project_dir()
folder='/Game/Garden/Meadow'
assets=unreal.AssetToolsHelpers.get_asset_tools()
lib=unreal.MaterialEditingLibrary
materials={}
for kind,stem in [('Small','Grass_cards'),('Tall','Grass_tall_card')]:
    textures={}
    for suffix in ['RGBA','Normal','MRAO']:
        task=unreal.AssetImportTask()
        name='T_'+kind+'_'+suffix
        for k,v in dict(filename=os.path.join(root,'Imports/GrassLOLIPOP/textures',stem+'_'+suffix+'.png'),destination_path=folder,destination_name=name,automated=True,replace_existing=True,save=True).items():task.set_editor_property(k,v)
        assets.import_asset_tasks([task])
        tex=unreal.load_asset(folder+'/'+name);assert tex
        tex.set_editor_property('srgb',suffix=='RGBA')
        if suffix!='RGBA':tex.set_editor_property('compression_settings',unreal.TextureCompressionSettings.TC_NORMALMAP if suffix=='Normal' else unreal.TextureCompressionSettings.TC_MASKS)
        tex.set_editor_property('lod_bias',0)
        unreal.EditorAssetLibrary.save_loaded_asset(tex);textures[suffix]=tex
    m=unreal.load_asset(folder+'/M_'+kind) or assets.create_asset('M_'+kind,folder,unreal.Material,unreal.MaterialFactoryNew())
    lib.delete_all_material_expressions(m)
    m.set_editor_property('blend_mode',unreal.BlendMode.BLEND_MASKED)
    m.set_editor_property('opacity_mask_clip_value',.38)
    m.set_editor_property('two_sided',True)
    m.set_editor_property('shading_model',unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE)
    def node(cls):return lib.create_material_expression(m,cls)
    def custom(code,inputs,typ=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
        e=node(unreal.MaterialExpressionCustom);e.set_editor_property('code',code);e.set_editor_property('output_type',typ)
        arr=[]
        for name in inputs:
            i=unreal.CustomInput();i.set_editor_property('input_name',name);arr.append(i)
        e.set_editor_property('inputs',arr)
        for name,(source,pin) in inputs.items():assert lib.connect_material_expressions(source,pin,e,name)
        return e
    samples={}
    for suffix,tex in textures.items():
        e=node(unreal.MaterialExpressionTextureSample);e.set_editor_property('texture',tex)
        e.set_editor_property('sampler_type',{'RGBA':unreal.MaterialSamplerType.SAMPLERTYPE_COLOR,'Normal':unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL,'MRAO':unreal.MaterialSamplerType.SAMPLERTYPE_MASKS}[suffix]);samples[suffix]=e
    p=node(unreal.MaterialExpressionWorldPosition);t=node(unreal.MaterialExpressionTime);c=node(unreal.MaterialExpressionVertexColor)
    col=custom('float patch=.5+.5*sin(P.x*.012+sin(P.y*.008)); return C*lerp(float3(.74,1.14,.78),float3(.94,1.22,.86),patch);',{'C':(samples['RGBA'],'RGB'),'P':(p,'')})
    lib.connect_material_property(col,'',unreal.MaterialProperty.MP_BASE_COLOR)
    lib.connect_material_property(samples['RGBA'],'A',unreal.MaterialProperty.MP_OPACITY_MASK)
    lib.connect_material_property(samples['Normal'],'RGB',unreal.MaterialProperty.MP_NORMAL)
    lib.connect_material_property(samples['MRAO'],'G',unreal.MaterialProperty.MP_ROUGHNESS)
    lib.connect_material_property(samples['MRAO'],'B',unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)
    sub=custom('return C*.48;',{'C':(col,'')});lib.connect_material_property(sub,'',unreal.MaterialProperty.MP_SUBSURFACE_COLOR)
    # Vertex green is the author-provided root-to-tip wind weight.
    wind=custom('float h=saturate(C.g); float gust=sin(P.x*.008+P.y*.011-T*1.7); float flutter=sin(T*3.1+P.x*.06-P.y*.04); return float3(gust*3.2+flutter*.45,sin(P.y*.013-T*1.2)*1.8,-abs(gust)*.4)*h*h;',{'P':(p,''),'T':(t,''),'C':(c,'')})
    lib.connect_material_property(wind,'',unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET)
    spec=node(unreal.MaterialExpressionConstant);spec.set_editor_property('r',.24);lib.connect_material_property(spec,'',unreal.MaterialProperty.MP_SPECULAR)
    lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m);materials[kind]=m
task=unreal.AssetImportTask();options=unreal.FbxImportUI()
options.set_editor_property('import_mesh',True);options.set_editor_property('import_as_skeletal',False)
options.set_editor_property('mesh_type_to_import',unreal.FBXImportType.FBXIT_STATIC_MESH)
options.set_editor_property('automated_import_should_detect_type',False)
options.set_editor_property('import_materials',False);options.set_editor_property('import_textures',False)
options.static_mesh_import_data.set_editor_property('combine_meshes',False)
options.static_mesh_import_data.set_editor_property('auto_generate_collision',False)
options.static_mesh_import_data.set_editor_property('vertex_color_import_option',unreal.VertexColorImportOption.REPLACE)
for k,v in dict(filename=os.path.join(root,'Imports/GrassLOLIPOP/source/Grass.fbx'),destination_path=folder+'/Meshes',automated=True,replace_existing=True,save=True,options=options).items():task.set_editor_property(k,v)
assets.import_asset_tasks([task])
report=[]
for path in task.get_editor_property('imported_object_paths'):
    mesh=unreal.load_asset(path)
    if not isinstance(mesh,unreal.StaticMesh):continue
    slots=[str(s.material_slot_name) for s in mesh.static_materials]
    for i,slot in enumerate(slots):mesh.set_material(i,materials['Tall' if 'tall' in slot.lower() else 'Small'])
    unreal.EditorAssetLibrary.save_loaded_asset(mesh)
    b=mesh.get_bounds();report.append(dict(path=path,slots=slots,origin=[b.origin.x,b.origin.y,b.origin.z],extent=[b.box_extent.x,b.box_extent.y,b.box_extent.z]))
with open(os.path.join(root,'Saved/meadow-import.json'),'w') as f:json.dump(report,f,indent=2)
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
unreal.log('GARDEN_MEADOW_IMPORTED '+str(len(report)))
