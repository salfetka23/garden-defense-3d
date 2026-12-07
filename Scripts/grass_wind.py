import unreal
lib=unreal.MaterialEditingLibrary
m=unreal.load_asset('/Game/Garden/Art/M_Grass');assert m
lib.delete_all_material_expressions(m)
def node(cls):return lib.create_material_expression(m,cls)
def custom(code,inputs,kind=unreal.CustomMaterialOutputType.CMOT_FLOAT3):
    e=node(unreal.MaterialExpressionCustom);e.set_editor_property('code',code);e.set_editor_property('output_type',kind)
    arr=[]
    for name in inputs:
        i=unreal.CustomInput();i.set_editor_property('input_name',name);arr.append(i)
    e.set_editor_property('inputs',arr)
    for name,(source,pin) in inputs.items():assert lib.connect_material_expressions(source,pin,e,name)
    return e
def output(e,prop):assert lib.connect_material_property(e,'',prop)
p=node(unreal.MaterialExpressionWorldPosition);t=node(unreal.MaterialExpressionTime);c=node(unreal.MaterialExpressionVertexColor)
color=custom('float h=saturate((P.z-.3)/26.7); float patch=sin(P.x*.009+sin(P.y*.012))*sin(P.y*.008); float tile=fmod(floor((P.x+80)/160)+floor((P.y+80)/160),2); float3 tip=lerp(float3(.66,.72,.80),float3(.96,.88,.94),smoothstep(0,1,h)); float3 pigment=lerp(float3(.88,.94,1.06),float3(1.06,.95,.88),patch*.5+.5); return C.rgb*tip*pigment*(.96+.09*patch)*lerp(.94,1.04,tile);',{'P':(p,''),'C':(c,'')})
uv=custom('return P.xy/95.0;',{'P':(p,'')},unreal.CustomMaterialOutputType.CMOT_FLOAT2)
tex=node(unreal.MaterialExpressionTextureSample);tex.set_editor_property('texture',unreal.load_asset('/Game/Garden/Art/T_SceneryDetail'))
tex.set_editor_property('sampler_type',unreal.MaterialSamplerType.SAMPLERTYPE_MASKS)
assert lib.connect_material_expressions(uv,'',tex,'UVs')
detail=custom('float root=1-smoothstep(1,8,P.z); return C*lerp(.90+.14*D.b,.80+.24*D.r,root);',{'C':(color,''),'D':(tex,'RGB'),'P':(p,'')})
output(detail,unreal.MaterialProperty.MP_BASE_COLOR)
em=custom('return C*.012;',{'C':(color,'')});output(em,unreal.MaterialProperty.MP_EMISSIVE_COLOR)
w=custom('float h=saturate((P.z-.3)/26.7); float gust=sin(P.x*.008+P.y*.011-T*1.7); float broad=.7+.3*sin(T*.45+P.y*.003); float flutter=sin(P.x*.06-P.y*.04+T*3.1); return float3((gust*4.0*broad+flutter*.65)*h*h,sin(P.y*.013-T*1.2)*2*h*h,-abs(gust)*.6*h);',{'P':(p,''),'T':(t,'')})
output(w,unreal.MaterialProperty.MP_WORLD_POSITION_OFFSET)
r=node(unreal.MaterialExpressionConstant);r.set_editor_property('r',.86);output(r,unreal.MaterialProperty.MP_ROUGHNESS)
s=node(unreal.MaterialExpressionConstant);s.set_editor_property('r',.22);output(s,unreal.MaterialProperty.MP_SPECULAR)
lib.recompile_material(m);unreal.EditorAssetLibrary.save_loaded_asset(m)
unreal.log('GRASS_WIND_READY')

