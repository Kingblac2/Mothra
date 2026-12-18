#include "VulkanPhysical.h"
#include <set>

namespace {
	bool checkDeviceExtensionSupport(const vk::PhysicalDevice& device, const std::vector<const char*>& requestedExtensions)
	{

		std::set<std::string> requiredExtensions(requestedExtensions.begin(), requestedExtensions.end());

		if (enableDebug) {
			std::cout << "Device can support extensions:\n";
		}


		for (vk::ExtensionProperties& extension : device.enumerateDeviceExtensionProperties()) {

			if (enableDebug) {
				std::cout << "\t\"" << extension.extensionName << "\"\n";
			}
			requiredExtensions.erase(extension.extensionName);

		}

		return requiredExtensions.empty();
	}
	void log_device_properties(const vk::PhysicalDevice& device)
	{
		vk::PhysicalDeviceProperties properties = device.getProperties();

		std::cout << "Device name: " << properties.deviceName << std::endl;

		std::cout << " Device type: ";
		switch (properties.deviceType)
		{
		case(vk::PhysicalDeviceType::eCpu):
			std::cout << "CPU\n";
			break;
		case(vk::PhysicalDeviceType::eDiscreteGpu):
			std::cout << "Discrete GPU\n";
			break;
		case(vk::PhysicalDeviceType::eIntegratedGpu):
			std::cout << "Integrated GPU\n";
			break;
		case(vk::PhysicalDeviceType::eVirtualGpu):
			std::cout << "Virtual GPU\n";
			break;
		default:
			std::cout << "Other\n";
		}
	}

	bool isSuitable(const vk::PhysicalDevice& device)
	{
		if (enableDebug) {
			std::cout << "Checking if device is suitable\n";
		}

		const std::vector<const char*> requestedExtensions = {
			VK_KHR_SWAPCHAIN_EXTENSION_NAME
		};

		if (enableDebug) {
			std::cout << "We are requesting device extensions:\n";

			for (const char* extension : requestedExtensions)
			{
				std::cout << "\t\"" << extension << "\"\n";
			}


		}
		if (bool extensionsSupported = checkDeviceExtensionSupport(device, requestedExtensions)) {
			if (enableDebug) {
				std::cout << "Device can support the requested extensions!\n";
			}
		}
		else
		{
			if (enableDebug) {
				std::cout << "Device can't support thr requested extension\n";
			}
			return false;
		}
		return true;
	}


	vk::PhysicalDevice choose_physical_device(const vk::Instance& instance)
	{
		if (enableDebug)
		{
			std::cout << "Choosing physical device....\n";
		}

		std::vector<vk::PhysicalDevice> availableDevices = instance.enumeratePhysicalDevices();

		if (enableDebug)
		{
			std::cout << "There are " << availableDevices.size() << " physical device avilables  on this system\n";
		}


		for (auto device : availableDevices)
		{
			if (enableDebug) {
				log_device_properties(device);
			}
			if (isSuitable(device))
			{
				return device;
			}
		}

		return nullptr;

	}

	
}


struct VulkanPhysicalDevice::Internal
{
    const vk::PhysicalDevice physicalDevice;

    Internal(const vk::Instance& instance)
        : physicalDevice(::choose_physical_device(instance)) {
    }
};

VulkanPhysicalDevice::VulkanPhysicalDevice(const vk::Instance& instance)
    : internal(mth::make_internal_ptr<Internal>(instance)) {
}

const vk::PhysicalDevice& VulkanPhysicalDevice::getPhysicalDevice() const
{
    return internal->physicalDevice;
}