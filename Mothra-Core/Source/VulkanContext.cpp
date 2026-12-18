#include "VulkanContext.h"
#include "VulkanSurface.h"
#include "Device.h"
#include "VulkanSwapchain.h"
namespace
{
	vk::UniqueInstance createInstance(vk::DispatchLoaderDynamic& DynamicLoader)
	{
		Instance handle;
		vk::Instance instance;
		instance = handle.CreateInstance();
		DynamicLoader = vk::DispatchLoaderDynamic(instance, vkGetInstanceProcAddr);

		return vk::UniqueInstance{ instance };
	}
}
struct VulkanContext::Internal
{
	const vk::UniqueInstance  instance;
	const VulkanPhysicalDevice	physical;
	vk::DispatchLoaderDynamic DynamicLoader;
	const VulkanSurface       surface;
	const VulkanDevice		  device;
	const VulkanSwapchain     swapchain;

	Internal() : instance(::createInstance(DynamicLoader)),
				 physical(VulkanPhysicalDevice(*instance)),
				 surface(VulkanSurface(*instance,physical)),
				 device(VulkanDevice(physical, surface.getSurface())),
				 swapchain(VulkanSwapchain(physical,device,surface))

	{ }
				
	~Internal()
	{
		// Write A Destructor , Device is being destroyed before the resources are destroyed which is casuing errors
	}
};

VulkanContext::VulkanContext() : internal(mth::make_internal_ptr<Internal>())
{
}
