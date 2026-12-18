#pragma once
#include <Instance.h>
#include "VulkanPhysical.h"
#include <Core/internal-ptr.h>
struct VulkanSurface 
{
	VulkanSurface(const vk::Instance& instance,
				  const VulkanPhysicalDevice& physicalDevice
		);
	const vk::SurfaceKHR& getSurface() const;

private:
	struct Internal;
	mth::internal_ptr<Internal>  internal;
};