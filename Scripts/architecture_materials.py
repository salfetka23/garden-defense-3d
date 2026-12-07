"""Separate architectural materials; no colour-based guessing of surface type."""
import unreal
lib=unreal.MaterialEditingLibrary
assets=unreal.AssetToolsHelpers.get_asset_tools()
folder='/Game/Garden/Art'
texture=unreal.load_asset(folder+'/T_SceneryDetail');assert texture
recipes={
 'GardenWood':dict(scale=85,detail='float rings=sin(U.x*105+sin(U.y*15)*1.8); float grain=.62*D.r+.38*(.5+.5*rings); return float3(.82+.24*grain,.80+.23*grain,.77+.22*grain);',height='D.r*.24',rough='.68+(1-D.r)*.18'),
 'GardenPlaster':dict(scale=65,detail='float cloud=sin(U.x*6.283)*sin(U.y*6.283); return float3(1,.985,.95)*(.94+.06*D.b+.025*cloud);',height='D.b*.10',rough='.89+(1-D.b)*.08'),
 'GardenClay':dict(scale=48,detail='float fired=sin(U.x*6.283+sin(U.y*12.566)); return float3(1.03,.98,.94)*(.84+.16*D.b+.045*fired);',height='D.b*.14+D.r*.06',rough='.66+(1-D.b)*.20'),
 'GardenStone':dict(scale=72,detail='float vein=sin(U.x*17+sin(U.y*11)*2+sin(U.x*5)); float mineral=.88+.10*D.b+.035*vein; return float3(.96,.99,1.04)*mineral;',height='D.b*.22+D.g*.06',rough='.82+(1-D.b)*.14')
}
for name,recipe in recipes.items():
 m=unreal.load_asset(folder+'/M_'+name) or assets.create_asset('M_'+name,folder,unreal.Material,unreal.MaterialFactoryNew())
 lib.delete_all_material_expressions(m);m.set_editor_property('tangent_space_normal',False)
 def node(cls):return lib.create_material_expression(m,cls)
 def custom(code,inputs,kind=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
  e=node(unreal.MaterialExpressionCustom);e.set_editor_property('code',code);e.set_editor_property('output_type',kind)
  a=[]
  for key in inputs:
   i=unreal.CustomInput();i.set_editor_property('input_name',key);a.append(i)
  e.set_editor_property('inputs',a)
  for key,(source,pin) in inputs.items():assert lib.connect_material_expressions(source,pin,e,key)
  return e
 def out(e,prop):assert lib.connect_material_property(e,'',prop)
 p=node(unreal.MaterialExpressionWorldPosition);n=node(unreal.MaterialExpressionVertexNormalWS);c=node(unreal.MaterialExpressionVertexColor)
 uv=custom('float3 w=abs(N); return (w.z>.6?P.xy:(w.x>w.y?P.yz:P.xz))/'+str(recipe['scale'])+'.0;',{'P':(p,''),'N':(n,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT2)
 tex=node(unreal.MaterialExpressionTextureSample);tex.set_editor_property('texture',texture);tex.set_editor_property('sampler_type',unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)
 assert lib.connect_material_expressions(uv,'',tex,'UVs')
 d=custom(recipe['detail'],{'D':(tex,'RGB'),'U':(uv,'')})
 color=custom('return C.rgb*D;',{'C':(c,''),'D':(d,'')});out(color,unreal.MaterialProperty.MP_BASE_COLOR)
 h=custom('return '+recipe['height']+';',{'D':(tex,'RGB')},unreal.CustomMaterialOutputType.CMOT_FLOAT1)
 bump=custom('float3 dx=ddx(P),dy=ddy(P);float3 a=cross(dy,N),b=cross(N,dx);float det=dot(dx,a);return normalize(abs(det)*N-sign(det)*(ddx(H)*a+ddy(H)*b)+N*1e-8);',{'P':(p,''),'N':(n,''),'H':(h,'')});out(bump,unreal.MaterialProperty.MP_NORMAL)
 rough=custom('return saturate('+recipe['rough']+');',{'D':(tex,'RGB')},unreal.CustomMaterialOutputType.CMOT_FLOAT1);out(rough,unreal.MaterialProperty.MP_ROUGHNESS)
 spec=node(unreal.MaterialExpressionConstant);spec.set_editor_property('r',.28);out(spec,unreal.MaterialProperty.MP_SPECULAR)
 lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m)
 unreal.log('ARCHITECTURE_MATERIAL_READY '+name)
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
