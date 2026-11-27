#pragma once

#include "pass.h"

enum {
	MAX_CASCADES = 8,
	CASCADE_SIZE = 128,
	PROBE_DIVISOR = 16,
	ANISOTROPY_SIZE = 6,
	MAX_DYNAMIC_LIGHTS = 128,
	MAX_STATIC_LIGHTS = 1024,
	LIGHTPROBE_OCT_SIZE = 6,
	SH_SIZE = 16
};

enum SDFGIPreprocessShaderVersion {
	PRE_PROCESS_SCROLL,
	PRE_PROCESS_SCROLL_OCCLUSION,
	PRE_PROCESS_JUMP_FLOOD_INITIALIZE,
	PRE_PROCESS_JUMP_FLOOD_INITIALIZE_HALF,
	PRE_PROCESS_JUMP_FLOOD,
	PRE_PROCESS_JUMP_FLOOD_OPTIMIZED,
	PRE_PROCESS_JUMP_FLOOD_UPSCALE,
	PRE_PROCESS_OCCLUSION,
	PRE_PROCESS_STORE,
	PRE_PROCESS_MAX
};

enum {
	DIRECT_LIGHT_MODE_STATIC,
	DIRECT_LIGHT_MODE_DYNAMIC,
	DIRECT_LIGHT_MODE_MAX
};

enum {
	INTEGRATE_MODE_PROCESS,
	INTEGRATE_MODE_STORE,
	INTEGRATE_MODE_SCROLL,
	INTEGRATE_MODE_SCROLL_STORE,
	INTEGRATE_MODE_MAX
};
struct SDFGIContext
{
    filament::backend::Handle<filament::backend::HwSampler> mSamplerHandle[3];
	filament::backend::Handle<filament::backend::HwProgram> mDefaultShader;
	filament::backend::Handle<filament::backend::HwPipeline> mDefaultPipeline;

	filament::backend::Handle<filament::backend::HwDescriptorSet> zeroSet[2];
	filament::backend::Handle<filament::backend::HwDescriptorSet> firstSet[2];
	filament::backend::Handle<filament::backend::HwDescriptorSet> thirdSet[2];

	filament::backend::Handle<filament::backend::HwComputeProgram> preprocessShader[PRE_PROCESS_MAX];
	filament::backend::Handle<filament::backend::HwComputeProgram> integrateShader[INTEGRATE_MODE_MAX];
	filament::backend::Handle<filament::backend::HwDescriptorSet> integrate_default_sky_uniform_set;
	filament::backend::Handle<filament::backend::HwDescriptorSet> integrate_uniform_set;
};



#define SAFE_DELETE(x) { if(x) delete x; x = NULL; }


void addMacro(ShaderInfo& shaderInfo, std::string first, std::string second);