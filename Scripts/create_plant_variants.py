"""Local prototype variants of the credited imported Peashooter mesh."""
import unreal,pathlib
root=pathlib.Path(unreal.Paths.project_dir())
source='/Game/Garden/Imported/Peashooter'
maps={};current=None
for line in (root/'Imports/Peashooter/Source/Peashooter/peashooter.mtl').read_text().splitlines():
    if line.startswith('newmtl '):current=line[7:]
    if line.startswith('map_Kd '):maps[current]=pathlib.Path(line[7:]).stem
lib=unreal.MaterialEditingLibrary;assets=unreal.AssetToolsHelpers.get_asset_tools()
for name,tint in [('FrostPeashooter',(0.22,1.05,1.65)),('FirePeashooter',(1.65,.36,.055))]:
    folder='/Game/Garden/Imported/'+name
    mesh=unreal.load_asset(folder+'/SM_'+name)
    if not mesh:mesh=unreal.EditorAssetLibrary.duplicate_asset(source+'/SM_Peashooter',folder+'/SM_'+name)
    assert mesh
    for index,slot in enumerate(mesh.static_materials):
        texname=maps[str(slot.material_slot_name)]
        name_m='M_'+str(slot.material_slot_name).replace('.','_')
        m=unreal.load_asset(folder+'/'+name_m) or assets.create_asset(name_m,folder,unreal.Material,unreal.MaterialFactoryNew())
        lib.delete_all_material_expressions(m);m.set_editor_property('two_sided',True)
        def node(cls):return lib.create_material_expression(m,cls)
        color=node(unreal.MaterialExpressionTextureSample)
        color.set_editor_property('texture',unreal.load_asset(source+'/T_'+texname))
        if 'Eye' not in texname:
            grey=node(unreal.MaterialExpressionDesaturation)
            fraction=node(unreal.MaterialExpressionConstant);fraction.set_editor_property('r',.88)
            lib.connect_material_expressions(fraction,'',grey,'Fraction')
            assert lib.connect_material_expressions(color,'RGB',grey,'')
            tintnode=node(unreal.MaterialExpressionConstant3Vector)
            tintnode.set_editor_property('constant',unreal.LinearColor(*tint,1))
            mix=node(unreal.MaterialExpressionMultiply)
            lib.connect_material_expressions(grey,'',mix,'A');lib.connect_material_expressions(tintnode,'',mix,'B')
            lib.connect_material_property(mix,'',unreal.MaterialProperty.MP_BASE_COLOR)
        else:lib.connect_material_property(color,'RGB',unreal.MaterialProperty.MP_BASE_COLOR)
        normal=node(unreal.MaterialExpressionTextureSample)
        normal.set_editor_property('texture',unreal.load_asset(source+'/T_'+texname.replace('_Color','_Normal')))
        normal.set_editor_property('sampler_type',unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
        lib.connect_material_property(normal,'RGB',unreal.MaterialProperty.MP_NORMAL)
        rough=node(unreal.MaterialExpressionConstant);rough.set_editor_property('r',.32 if name.startswith('Frost') else .55)
        lib.connect_material_property(rough,'',unreal.MaterialProperty.MP_ROUGHNESS)
        lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m);mesh.set_material(index,m)
    unreal.EditorAssetLibrary.save_loaded_asset(mesh)
unreal.log('PLANT_VARIANTS_READY')
