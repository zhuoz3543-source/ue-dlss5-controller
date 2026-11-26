import unreal
path = '/Game/Plugins/DLSS5'
name = 'BP_DLSS5_Controller'
parent = unreal.load_class(None, '/Script/DLSSControl.DLSSControlVolume')
if not parent:
    raise RuntimeError('DLSSControl native module did not load')
asset = unreal.load_asset(path + '/' + name)
if not asset:
    factory = unreal.BlueprintFactory()
    factory.set_editor_property('parent_class', parent)
    asset = unreal.AssetToolsHelpers.get_asset_tools().create_asset(name, path, unreal.Blueprint, factory)
if not asset:
    raise RuntimeError('Blueprint creation failed')
unreal.BlueprintEditorLibrary.compile_blueprint(asset)
cdo = unreal.get_default_object(asset.generated_class())
for prop in ['enable_dlss5', 'nr_preset', 'local_tone_intensity', 'use_motion_vectors', 'enable_film_grain', 'enable_vignette', 'enable_color_grading']:
    unreal.log('DLSS_CONTROL_PROPERTY ' + prop + ' = ' + str(cdo.get_editor_property(prop)))
if not unreal.EditorAssetLibrary.save_loaded_asset(asset):
    raise RuntimeError('Blueprint save failed')
unreal.log('Created /Game/Plugins/DLSS5/BP_DLSS5_Controller')


