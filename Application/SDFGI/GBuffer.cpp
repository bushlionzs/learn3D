#include "OgreHeader.h"
#include "GBuffer.h"
#include "engine_struct.h"
#include <OgreRoot.h>
#include <OgreRenderTarget.h>

GBuffer::GBuffer(SDFGIContext& context)
    :mContext(context)
{

}

bool GBuffer::initialize()
{
    if (!loadAndCompileShaders())
        return false;
    updateDescriptorSet();
    return true;
}

void GBuffer::update(float delta)
{

}

void GBuffer::execute(RenderContext& context)
{
    
}

bool GBuffer::loadAndCompileShaders()
{
    
    return true;
}

void GBuffer::updateDescriptorSet()
{
    
    
}