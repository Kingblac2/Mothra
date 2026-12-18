#include"MothraCore.h"
#include "Core/Application.h"



MothraLayer::MothraLayer() : ctx()
{
	
	//m_DynamicLoader = vk::DispatchLoaderDynamic(m_VulkanInstance, vkGetInstanceProcAddr);
	//
	//
	//auto handle = Core::Application::Get().GetWindow()->GetHandle();
	//if (glfwCreateWindowSurface(m_VulkanInstance,handle, nullptr, &c_style_surface) != VK_SUCCESS)
	//{
	//	if (enableDebug) {
	//		std::cout << "Failed to abstrtact the glfw surface for vulkan.\n";
	//	}
	//}
	//else if (enableDebug)
	//{
	//	std::cout << "Succesfully abstracted the glfw surface for VUlKAN.\n";
	//}
	//
	//m_device.Create();

}


void MothraLayer::OnEvent(Core::Event& event)
{

}

void MothraLayer::OnUpdate(float ts)
{
}

void MothraLayer::OnRender()
{

}

MothraLayer::~MothraLayer()
{
}