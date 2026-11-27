#pragma once
#include "VulkanCommon.h"
#include "renderSystem.h"
#include "SHADER.H"
#include <VulkanStagePool.h>
#include <VulkanHandles.h>
#include <VulkanResourceAllocator.h>
#include <VulkanResources.h>
#include <VulkanCommands.h>
#include <VulkanSwapChain.h>
#include <VulkanPlatform.h>
#include <VulkanDescriptorPool.h>
#include <VulkanContext.h>

class VertexDeclaration;
class VulkanGraphicsCommandList;
class VulkanFrame;
class VulkanWindow;
class VulkanPipelineCache;
class VulkanPipelineLayoutCache;
class VulkanLayoutCache;
class Ogre::ICamera;

class VulkanRenderSystemBase: public RenderSystem
{
    struct SubgroupCapabilities {
        uint32_t size = 0;
        uint32_t min_size = 0;
        uint32_t max_size = 0;
        VkShaderStageFlags supported_stages = 0;
        VkSubgroupFeatureFlags supported_operations = 0;
        VkBool32 quad_operations_in_all_stages = false;
        bool size_control_is_supported = false;
    };
public:
	VulkanRenderSystemBase();
	~VulkanRenderSystemBase();
public:
    virtual bool engineInit(bool raytracing) override;

    virtual Ogre::OgreTexture* createManualTexture(
        const std::string& name,
        Ogre::TextureProperty* texProperty)override;
    virtual Handle<HwTexture> createTexture(
        const std::string& name,
        Ogre::TextureProperty* texProperty)override;
    virtual void ready();
    virtual Ogre::RenderWindow* createRenderWindow(
        const CreateWindowDesc& desc) override;

    virtual Ogre::RenderTarget* createRenderTarget(
        const String& name, 
        TextureProperty& texProperty) override;
    virtual void clearRenderTarget(
        Ogre::RenderTarget*, 
        const Ogre::Vector4& color,
        const Ogre::TextureSubresourceRange& subresources) override;
    virtual void clearRenderTexture(
        OgreTexture*, 
        const Ogre::Vector4& color,
        const Ogre::TextureSubresourceRange& subresources,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh
    )override;
    virtual void frameStart() override;
    virtual void frameEnd() override;
    virtual void setViewport(
        float x, float y, float width, float height, float minDepth, float maxDepth,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh);
    virtual void setScissor(
        uint32_t x, uint32_t y, uint32_t width, uint32_t height,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh);
    virtual void beginRenderPass(RenderPassInfo& renderPassInfo) override;
    virtual void endRenderPass(RenderPassInfo& renderPassInfo) override;
    virtual void bindPipeline(
        Handle<HwPipeline> pipelineHandle);
    virtual void bindDescriptorSets(
        filament::backend::Handle<filament::backend::HwPipeline> pipelineHandle,
        const filament::backend::Handle<filament::backend::HwDescriptorSet>* descSets,
        uint32_t setCount);
    virtual void draw(uint32_t vertexCount,
        uint32_t instanceCount,
        uint32_t firstVertex,
        uint32_t firstInstance,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh
    ) override;
    virtual void drawIndexed(
        uint32_t indexCount,
        uint32_t instanceCount,
        uint32_t firstIndex,
        uint32_t vertexOffset,
        uint32_t firstInstance,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh);
    virtual void drawIndexedIndirect(
        Handle<HwBufferObject> drawBuffer,
        uint32_t offset,
        uint32_t drawCount,
        uint32_t stride,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh
    );

    void bindComputePipeline(
        Handle<HwComputeProgram> pipelineHandle,
        Handle<HwCommandBuffer> cbh,
        const Handle<HwDescriptorSet>* descSets,
        uint32_t setCount)override;

    virtual void bindComputePipeline(
        filament::backend::Handle<filament::backend::HwComputeProgram> computeProgramHandle,
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh);

    virtual void bindDescriptorSet(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwComputeProgram> computeProgramHandle,
        filament::backend::Handle<filament::backend::HwDescriptorSet>dsh);

    virtual void updateComputePushConstant(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwComputeProgram> computeProgramHandle,
        void* pdata,
        uint32_t size
    );

    void dispatchComputeShader(int32_t x, int32_t y, int32_t z,
        filament::backend::Handle<filament::backend::HwCommandBuffer>*)override;

    virtual void present() override;

    virtual void copyImage(
        Handle<HwCommandBuffer> cbh,
        Ogre::RenderTarget* dst,
        Ogre::RenderTarget* src,
        ImageCopyDesc& desc) override;

    virtual void copyImage(
        filament::backend::Handle<filament::backend::HwCommandBuffer>cbh,
        Ogre::OgreTexture* dst,
        Ogre::OgreTexture* src,
        Ogre::ImageCopyDesc& desc) override;

    virtual void copyBuffer(
        Handle<HwBufferObject> src,
        uint32_t srcOffset,
        Handle<HwBufferObject> dst,
        uint32_t dstOffset,
        uint32_t size,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh
    ) override;
    virtual void copyBufferToTexture(
        Handle<HwCommandBuffer> cbh,
        Handle<HwBufferObject> boh,
        Ogre::OgreTexture* tex,
        Ogre::ImageCopyBufferDesc& desc
    )override;
protected:
    virtual void pushGroupMarker(Handle<HwCommandBuffer> cbh, const char* maker, const Ogre::Vector3i& color)override;
    virtual void popGroupMarker(Handle<HwCommandBuffer> cbh);
    virtual void getFamilyInfo(FamilyInfo& desc)override;
    virtual uint8_t* bufferMap(Handle<HwBufferObject> bufHandle)override;
    virtual void bufferUnmap(Handle<HwBufferObject> bufHandle, Handle<HwCommandBuffer> cbh)override;
    virtual void bindVertexBuffer(
        Handle<HwBufferObject> bufHandle, 
        uint32_t binding,
        uint32_t vertexSize);
    virtual void bindIndexBuffer(
        Handle<HwBufferObject>, 
        uint32_t indexSize,
        uint32_t offset) ;
    virtual Handle<HwBufferObject> createBufferObject(
        BufferDesc& desc) override;

    virtual void updateBufferObject(
        Handle<HwBufferObject> boh,
        const char* data, 
        uint32_t size,
        uint32_t offset,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh) override;
    virtual bool getBufferInfo(
        filament::backend::Handle<filament::backend::HwBufferObject> boh,
        Ogre::BufferDesc& desc)override;

    virtual void clearBufferObject(
        filament::backend::Handle<filament::backend::HwBufferObject> boh,
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh
    )override;
    bool getBufferObject(Handle<HwBufferObject> boh,
        char* data,
        uint32_t size,
        uint32_t offset) override;
    virtual Handle<HwDescriptorSet> createDescriptorSet(
        Handle<HwProgram> programHandle,
        uint32_t set) override;
    virtual Handle<HwDescriptorSet> createDescriptorSet(
        Handle<HwComputeProgram> programHandle,
        uint32_t set) override;
    virtual Handle<HwPipelineLayout> createPipelineLayout(std::array<Handle<HwDescriptorSetLayout>, 4>& layouts) override;
    virtual Handle<HwProgram> createShaderProgram(
        const ShaderInfo& mShaderInfo, 
        VertexDeclaration* decl) override;
    virtual Handle<HwSampler> createTextureSampler(filament::backend::SamplerParams& samplerParams);
    virtual Handle<HwComputeProgram> createComputeProgram(const ShaderInfo& mShaderInfo) override;
    virtual Handle<HwPipeline> createPipeline(
        backend::RasterState& rasterState, 
        Handle<HwProgram>& program) override;
    
    virtual void updateDescriptorSet(
        Handle<HwDescriptorSet> dsh,
        uint32_t count,
        const DescriptorData* pParams
    );
    virtual void resourceBarrier(
        uint32_t numBufferBarriers,
        BufferBarrier* pBufferBarriers,
        uint32_t textureBarrierCount,
        TextureBarrier* pTextureBarriers,
        uint32_t numRtBarriers,
        RenderTargetBarrier* pRtBarriers,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* dsh,
        QueueType queueType = QUEUE_TYPE_GRAPHICS
    )  override;
    virtual void beginDefaultCommandList();
    virtual void flushDefaultCommandList(filament::backend::Handle<filament::backend::HwCommandQueue> cqh, bool waitCmd) override;

    virtual void flushCmd(
        filament::backend::Handle<filament::backend::HwCommandQueue> cqh,
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        bool waitCmd) override;
    virtual void destroyBufferObject(Handle<HwBufferObject> bufHandle);

    virtual uint32_t getAlignmentSize(BufferObjectBinding bufferType);

    virtual Handle<HwFence> createFence(bool signaled) override;
    virtual void waitFence(Handle<HwFence> fh) override;

    virtual Handle<HwSemaphore> createSemaphore()override;
    virtual Handle<HwCommandBuffer> createCommandBuffer(Ogre::QueueType type) override;
    virtual void beginCommandBuffer(filament::backend::Handle<filament::backend::HwCommandBuffer> cbh) override;
    virtual void endCommandBuffer(filament::backend::Handle<filament::backend::HwCommandBuffer> cbh) override;
    virtual void clearCommandBuffer(filament::backend::Handle<filament::backend::HwCommandBuffer> cbh) override;
    virtual Handle<HwCommandQueue> createCommandQueue(Ogre::QueueType type, uint32_t queueIndex)override;

    virtual Handle<HwSwapChain> createSwapChain(Ogre::RenderWindow* renderWindow) override;
    virtual void swapChainResize(
        Handle<HwCommandQueue> cqh,
        Handle<HwSwapChain> sch);
    virtual void swapChainAcquire(
        filament::backend::Handle<filament::backend::HwCommandQueue> cqh,
        filament::backend::Handle<filament::backend::HwSwapChain> sch,
        SwapChainInfo& scInfo) override;

    virtual Handle<HwShader> createShader(Ogre::ShaderDesc& desc) override;

    virtual Handle<HwPipeline> createPipeline(
        Ogre::PipelineCreateInfo& pipelineCreateInfo,
        Handle<HwShader>& shader
    )override;
    virtual filament::backend::Handle<filament::backend::HwPipeline> createComputePipeline(
        filament::backend::Handle<filament::backend::HwShader>& shader
    )override;
    virtual Handle<HwDescriptorSet> createDescriptorSet(
        Handle<HwShader> programHandle,
        uint32_t set)override;
    virtual void executeAndPresent(
        filament::backend::Handle<filament::backend::HwCommandQueue> cqh,
        filament::backend::Handle<filament::backend::HwSemaphore>* wait_sph,
        uint32_t wait_sp_size,
        filament::backend::Handle<filament::backend::HwCommandBuffer>* cbh,
        uint32_t cb_size,
        filament::backend::Handle<filament::backend::HwSemaphore>* cmd_sph,
        uint32_t cmd_sp_size,
        filament::backend::Handle<filament::backend::HwFence> fh,
        filament::backend::Handle<filament::backend::HwSwapChain>* sch,
        uint32_t sc_size
    )override;

    virtual void updatePushConstants(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwShader> sh,
        uint32_t offset,
        const char* data,
        uint32_t size)override;
    virtual void bindVertexBuffer(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        uint32_t binding_count,
        const filament::backend::Handle<filament::backend::HwBufferObject>* bufHandle,
        const uint64_t* p_offsets)override;
    virtual void bindIndexBuffer(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwBufferObject> bufHandle,
        uint32_t indexSize,
        uint32_t offset)override;
    virtual void bindPipeline(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwPipeline> pipelineHandle)override;

    virtual void bindDescriptorSet(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwShader> sh,
        filament::backend::Handle<filament::backend::HwDescriptorSet>dsh)override;
    void bindDescriptorSet(
        filament::backend::Handle<filament::backend::HwCommandBuffer> cbh,
        filament::backend::Handle<filament::backend::HwProgram> ph,
        filament::backend::Handle<filament::backend::HwDescriptorSet>dsh)override;
    virtual uint64_t limit_get(Ogre::Limit limit)override;
    RenderSystem::TransferContext* getTransferContext()override;
protected:
    void bingingUpdate(
        vks::tools::BingdingInfo& bindingMap,
        vks::tools::BingdingInfo& results,
        VkShaderStageFlagBits flagBits);
protected:
    VulkanWindow* mRenderWindow;
    VkCommandBuffer mCommandBuffer = VK_NULL_HANDLE;


    VkDescriptorPool       pEmptyDescriptorPool;
    VkDescriptorSetLayout  pEmptyDescriptorSetLayout;
    VkDescriptorSet        pEmptyDescriptorSet;


    VulkanPipelineCache* mPipelineCache = nullptr;
    VulkanPipelineLayoutCache* mPipelineLayoutCache = nullptr;
    VulkanLayoutCache* mVulkanLayoutCache = nullptr;
    VmaAllocator mAllocator = VK_NULL_HANDLE;
    VulkanResourceAllocator mResourceAllocator;
    VulkanStagePool* mStagePool;
    VulkanCommands* mCommands;
    VulkanPlatform* mVulkanPlatform;
    DescriptorInfinitePool* mDescriptorInfinitePool = nullptr;
    VulkanContext mVulkanContext;

    VulkanSettings* mVulkanSettings;

    VkPipeline mLastPipeline;
    VkPhysicalDeviceProperties physical_device_properties;
    SubgroupCapabilities subgroup_capabilities;

    RenderSystem::TransferContext mTransferContext[2];

    Handle<HwFence> mFlushFence;
};