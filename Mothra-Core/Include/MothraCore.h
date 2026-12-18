#pragma once

#include <Core/Layer.h>
#include <Core/InputEvents.h>
#include <Core/WindowEvents.h>
#include <Core/internal-ptr.h>

#include "Instance.h"
#include "Device.h"
#include "VulkanContext.h"
class MothraLayer : public Core::Layer
{
public:
    MothraLayer();
    virtual ~MothraLayer();

	virtual void OnEvent(Core::Event& event) override;

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;
private:
	bool OnMouseButtonPressed(Core::MouseButtonPressedEvent& event);
	bool OnMouseMoved(Core::MouseMovedEvent& event);
	bool OnWindowClosed(Core::WindowClosedEvent& event);

private:
	Instance m_Instance;
	vk::Instance m_VulkanInstance;
	vk::DispatchLoaderDynamic m_DynamicLoader;
	VkSurfaceKHR  c_style_surface;	
	vk::DebugUtilsMessengerEXT debugMessenger;

private:
	VulkanContext ctx;

	
};
