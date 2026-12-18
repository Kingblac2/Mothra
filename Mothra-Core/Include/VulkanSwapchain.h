#pragma once
#include "VulkanSurface.h"
#include "Device.h"

struct  VulkanImageView;
struct VulkanSwapchainFormat
{
	vk::ColorSpaceKHR colorSpace;
	vk::Format        colorFormat;
};

struct SwapChainSupportDetails {
	vk::SurfaceCapabilitiesKHR        capabilities;
	std::vector<vk::SurfaceFormatKHR> formats;
	std::vector<vk::PresentModeKHR>   presentModes;
};

struct VulkanSwapchain
{
	VulkanSwapchain(const VulkanPhysicalDevice& physicalDevice,
					const VulkanDevice& device,
					const VulkanSurface& surface
					);



	const vk::SwapchainKHR& getSwapchain() const;


	const std::vector<VulkanImageView>& getImageViews() const;
private:
	struct Internal;
	mth::internal_ptr<Internal> internal;
};