#include "VulkanSurface.h"
#include <Core/Application.h>
namespace{

	vk::UniqueSurfaceKHR createSurface(const vk::Instance& instance,
		const VulkanPhysicalDevice& physicalDevice)
	{
		VkSurfaceKHR surface;

		auto handle = Core::Application::Get().GetWindow()->GetHandle();
		if (glfwCreateWindowSurface(instance, handle, nullptr, &surface) != VK_SUCCESS)
		{
			if (enableDebug) {
				std::cout << "Failed to abstrtact the glfw surface for vulkan.\n";
			}
		}
		else if (enableDebug)
		{
			std::cout << "Succesfully abstracted the glfw surface for VUlKAN.\n";
		}

		return  vk::UniqueSurfaceKHR{ surface, instance };;
	}


}


struct VulkanSurface::Internal 
{
	const vk::UniqueSurfaceKHR surface;

	Internal(const vk::Instance& instance,
		const VulkanPhysicalDevice& physicalDevice) : surface(::createSurface(instance, physicalDevice))
	{}
};

VulkanSurface::VulkanSurface(const vk::Instance& instance, const VulkanPhysicalDevice& physicalDevice):
	internal(mth::make_internal_ptr<Internal>(instance,physicalDevice))
{
}

const vk::SurfaceKHR& VulkanSurface::getSurface() const
{
	return *internal->surface;
}