#pragma once
#include "Instance.h"
#include "VulkanPhysical.h"
#include <Core/internal-ptr.h>
struct QueueConfig;
namespace Helper {

	
	QueueConfig  findQueueFamilies(const VulkanPhysicalDevice &device, vk::SurfaceKHR surface);

	vk::Device createDevice(const VulkanPhysicalDevice& physicalDevice,
							const QueueConfig&	queueConfig);
}

struct QueueConfig  {
	std::optional<uint32_t> graphicsFamily;
	std::optional<uint32_t> presentFamily;

	bool isComplete() {
		return graphicsFamily.has_value() && presentFamily.has_value();
	}
};


struct VulkanDevice {

	VulkanDevice(const VulkanPhysicalDevice& physicalDevice,
		const VkSurfaceKHR& surface);

	const vk::Device& getDevice() const;

	uint32_t getGraphicsQueueIndex() const;

	uint32_t getPresentationQueueIndex() const;


private:
	struct Internal;
	mth::internal_ptr<Internal> internal;
};