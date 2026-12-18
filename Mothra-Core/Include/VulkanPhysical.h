#pragma once
#include "Instance.h"
#include <Core/internal-ptr.h>


struct VulkanPhysicalDevice
{
    VulkanPhysicalDevice(const vk::Instance& instance);

    const vk::PhysicalDevice& getPhysicalDevice() const;

private:
    struct Internal;
    mth::internal_ptr<Internal> internal;
};