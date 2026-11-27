#pragma once
#include <DriverBase.h>
#include "SDFGIContext.h"

class GBuffer: public PassBase
{
public:
    GBuffer(SDFGIContext& context);
    virtual bool initialize();
    virtual void update(float delta);
    virtual void execute(RenderContext& context);
private:
    bool loadAndCompileShaders();

    void updateDescriptorSet();
private:
    filament::backend::Handle<filament::backend::HwRaytracingProgram> mProgramHandle;

    std::vector<filament::backend::Handle<filament::backend::HwDescriptorSet>> mGBufferZeroSets;

    SDFGIContext& mContext;
};