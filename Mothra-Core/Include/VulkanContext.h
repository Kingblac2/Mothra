#pragma once

#include <Core/internal-ptr.h>
#include "Instance.h"
struct VulkanContext
{
public:
	VulkanContext();


private:
	//static Instance m_instance;
	struct Internal;
	mth::internal_ptr<Internal> internal;

	//friend Internal;
};