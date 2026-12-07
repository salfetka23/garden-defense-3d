import os, runpy, unreal
here=os.path.dirname(__file__)
runpy.run_path(os.path.join(here,'scenery_materials.py'))
runpy.run_path(os.path.join(here,'grass_wind.py'))
unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True,True)
unreal.log('TEXTURE_DETAIL_READY_2048')
