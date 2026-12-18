#pragma once
#include "Device.h"

struct	VulkanImageView
{
	VulkanImageView(const vk::Device& device,
		const vk::Image& image,
		const vk::Format& format,
		const vk::ImageAspectFlags& aspectFlags,
		const uint32_t& mipLevels);

	const vk::ImageView& getImageViews() const;

private:
	struct Internal;
	mth::internal_ptr<Internal> internal;
};