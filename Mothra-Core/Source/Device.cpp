#include "Device.h"

QueueConfig  Helper::findQueueFamilies(const VulkanPhysicalDevice&physicaldevice, vk::SurfaceKHR surface)
{
	QueueConfig  indices;

	vk::PhysicalDevice device = physicaldevice.getPhysicalDevice();
	std::vector<vk::QueueFamilyProperties> queueFamilies = device.getQueueFamilyProperties();

	if (enableDebug) {
		std::cout << "System can support " << queueFamilies.size() << " queue families.\n";
	}

	int i = 0;
	for (auto queueFamily : queueFamilies)
	{
		if (queueFamily.queueFlags & vk::QueueFlagBits::eGraphics)
		{
			indices.graphicsFamily = i;
			indices.presentFamily = i;

			if (enableDebug) {
				std::cout << "Queue Family " << i << " is suitable for graphics and presenting." << std::endl;
			}
		}
		if (device.getSurfaceSupportKHR(i, surface)) {
			indices.presentFamily = i;
			if (enableDebug) {
				std::cout << "Queue Family " << i << " is suitable for presenting\n";
			}
		}
		if (indices.isComplete())
		{
			break;
		}
		i++;
	}
	return indices;
}

vk::Device Helper::createDevice(const VulkanPhysicalDevice& physicalDevice, const QueueConfig& queueConfig)
{

	std::vector<uint32_t> uniqueIndices;
	uniqueIndices.push_back(queueConfig.graphicsFamily.value());
	if (queueConfig.graphicsFamily.value() != queueConfig.presentFamily.value())
	{
		uniqueIndices.push_back(queueConfig.presentFamily.value());
	}

	float queuePriority = 1.0f;
	std::vector<vk::DeviceQueueCreateInfo> queueCreateInfo;
	for (uint32_t queueFamilyIndex : uniqueIndices)
	{
		queueCreateInfo.push_back(vk::DeviceQueueCreateInfo(
			vk::DeviceQueueCreateFlags(), queueFamilyIndex,
			1, &queuePriority
		));
	}

	std::vector<const char*> device_extension = {
		VK_KHR_SWAPCHAIN_EXTENSION_NAME
	};
	vk::PhysicalDeviceFeatures deviceFeatures = vk::PhysicalDeviceFeatures();
	std::vector<const char*> enabledLayers;
	if (enableDebug)
	{
		enabledLayers.push_back("VK_LAYER_KHRONOS_validation");
	}
	vk::DeviceCreateInfo deviceInfo = vk::DeviceCreateInfo(
		vk::DeviceCreateFlags(),
		queueCreateInfo.size(), queueCreateInfo.data(),
		enabledLayers.size(), enabledLayers.data(),
		device_extension.size(), device_extension.data(),
		&deviceFeatures

	);

	auto device = physicalDevice.getPhysicalDevice();
	return device.createDevice(deviceInfo);
}




struct VulkanDevice::Internal
{
	const QueueConfig  queueConfig;
	const vk::UniqueDevice   device;


	Internal(const VulkanPhysicalDevice& physicalDevice, const VkSurfaceKHR& surface)
		: queueConfig(Helper::findQueueFamilies(physicalDevice, surface)),
		device(Helper::createDevice(physicalDevice, queueConfig)) {
	}

	~Internal()
	{
		device->waitIdle();
	}
};

VulkanDevice::VulkanDevice(const VulkanPhysicalDevice& physicalDevice, const VkSurfaceKHR& surface) :
	internal(mth::make_internal_ptr<Internal>(physicalDevice,surface))
{
}
const vk::Device& VulkanDevice::getDevice() const
{
	return *internal->device;
}

uint32_t VulkanDevice::getGraphicsQueueIndex() const
{
	return *internal->queueConfig.graphicsFamily;
}

uint32_t VulkanDevice::getPresentationQueueIndex() const
{
	return *internal->queueConfig.presentFamily;
}



