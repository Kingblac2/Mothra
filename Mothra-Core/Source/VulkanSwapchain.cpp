#include "VulkanSwapchain.h"
#include "VulkanImage.h"
#include <Core/Application.h>

namespace {
    SwapChainSupportDetails query_swapchain_support(const VulkanPhysicalDevice& device, const VulkanSurface& surface) {
        SwapChainSupportDetails details;

        vk::PhysicalDevice physicaldevice{ device.getPhysicalDevice() };
        vk::SurfaceKHR     Surface{ surface.getSurface() };


        details.capabilities = physicaldevice.getSurfaceCapabilitiesKHR(Surface);


        details.formats = physicaldevice.getSurfaceFormatsKHR(Surface);

        details.presentModes = physicaldevice.getSurfacePresentModesKHR(Surface);

        return details;
    }

    VulkanSwapchainFormat getFormat(const VulkanPhysicalDevice& physicalDevice,
        const VulkanSurface& surface)
    {
        static const std::string logTag{ "ast::VulkanSwapchain::getFormat" };

        // We need to make sure that there is at least one surface format compatible with our surface.
        std::vector<vk::SurfaceFormatKHR> availableSurfaceFormats{
            physicalDevice.getPhysicalDevice().getSurfaceFormatsKHR(surface.getSurface()) };

        size_t availableFormatCount{ availableSurfaceFormats.size() };

        if (availableFormatCount == 0)
        {
            throw std::runtime_error(logTag + ": No compatible surface formats found.");
        }

        // Take the first format as a 'default'.
        vk::SurfaceFormatKHR defaultFormat{ availableSurfaceFormats[0] };

        // If there is only one surface with an undefined format, we will manually choose one.
        if (availableFormatCount == 1 && defaultFormat.format == vk::Format::eUndefined)
        {
            std::cout << (logTag, "Surface format is undefined: defaulting to eSrgbNonlinear + eR8G8B8Unorm.");
            return VulkanSwapchainFormat{ vk::ColorSpaceKHR::eSrgbNonlinear, vk::Format::eR8G8B8Unorm };
        }

        // We will look through the available formats, attempting to prefer the eR8G8B8Unorm type.
        for (const auto& availableFormat : availableSurfaceFormats)
        {
            if (availableFormat.format == vk::Format::eR8G8B8Unorm)
            {
                std::cout << (logTag, "Found supported eR8G8B8Unorm surface format.");
                return VulkanSwapchainFormat{ availableFormat.colorSpace, availableFormat.format };
            }
        }

        // Otherwise we will just have to use the first available format.
        std::cout << (logTag, "Surface format eR8G8B8Unorm not found, using default available format.");
        return VulkanSwapchainFormat{ defaultFormat.colorSpace, defaultFormat.format };
    }

    vk::Extent2D getExtent()
    {
        int drawableWidth;
        int drawableHeight;

        auto handle = Core::Application::Get().GetWindow()->GetHandle();
        glfwGetFramebufferSize(handle, &drawableWidth, &drawableHeight);

        return vk::Extent2D{
            static_cast<uint32_t>(drawableWidth),
            static_cast<uint32_t>(drawableHeight) };
    }


    vk::SurfaceFormatKHR choose_swap_surface_format(const std::vector<vk::SurfaceFormatKHR>& availableFormats, vk::Format desiredFormat)
    {
        for (const auto& availableFormat : availableFormats)
        {
            if (availableFormat.format == desiredFormat)
            {
                return availableFormat;
            }
        }

        // Fallback
        return availableFormats[0];
    }

    vk::PresentModeKHR choose_swap_present_mode(const std::vector<vk::PresentModeKHR>& availablePresentModes, vk::PresentModeKHR desiredMode)
    {
        for (const auto& availablePresentMode : availablePresentModes)
        {
            if (availablePresentMode == desiredMode)
            {
                return availablePresentMode;
            }
        }

        // Fallback
        return vk::PresentModeKHR::eFifo;
    }

    vk::Extent2D choose_swap_extent(const vk::SurfaceCapabilitiesKHR& capabilities, vk::Extent2D actualExtent)
    {
        if (capabilities.currentExtent.width != (std::numeric_limits<uint32_t>::max)())
        {
            return capabilities.currentExtent;
        }
        else
        {

            actualExtent.width = std::clamp(actualExtent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
            actualExtent.height = std::clamp(actualExtent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

            return actualExtent;
        }
    }

    vk::UniqueSwapchainKHR createSwapcain(const VulkanPhysicalDevice& physicalDevice, const VulkanDevice& device, const VulkanSurface& surface, vk::Extent2D actualExtent, uint32_t imageCount, vk::Format userDefinedcolorFormat, vk::PresentModeKHR userDefinedPresentMode, const vk::SurfaceTransformFlagBitsKHR& transform)
    {
        SwapChainSupportDetails swapChainSupport = query_swapchain_support(physicalDevice, surface);
        uint32_t                queueFamilyIndices[] = { device.getGraphicsQueueIndex(), device.getPresentationQueueIndex() };

        vk::SurfaceFormatKHR surfaceFormat = choose_swap_surface_format(swapChainSupport.formats, userDefinedcolorFormat);
        vk::PresentModeKHR   presentMode = choose_swap_present_mode(swapChainSupport.presentModes, userDefinedPresentMode);
        vk::Extent2D         extent = choose_swap_extent(swapChainSupport.capabilities, actualExtent);


        // We will pick a minimum image count of +1 to the minimum supported on the device.
        uint32_t minimumImageCount{ swapChainSupport.capabilities.minImageCount + 1 };
        uint32_t maxImageCount{ swapChainSupport.capabilities.maxImageCount };

        // Make sure our image count doesn't exceed any maximum if there is one.
        // Note: The Vulkan docs state that a value of 0 doesn't mean there is
        // a limit of 0, it means there there is no limit.
        if (maxImageCount > 0 && minimumImageCount > maxImageCount)
        {
            imageCount = maxImageCount;
        }
        else {
           imageCount = minimumImageCount;
        }
        vk::SwapchainCreateInfoKHR createInfo{
              vk::SwapchainCreateFlagsKHR(),            // Flags
              surface.getSurface(),                     // Surface
              imageCount,                              // Minimum image count
              surfaceFormat.format,                       // Image format
              surfaceFormat.colorSpace,                        // Image color space
              extent,                                   // Image extent
              1,                                        // Image array layers
              vk::ImageUsageFlagBits::eColorAttachment, // Image usage
              vk::SharingMode::eExclusive,              // Image sharing mode
              0,                                        // Queue family index count
              nullptr,                                  // Queue family indices
              transform,                                // Pre transform
              vk::CompositeAlphaFlagBitsKHR::eOpaque,   // Composite alpha
              presentMode,                         // Present mode
              VK_TRUE,                                  // Clipped
              vk::SwapchainKHR() };


        if (device.getGraphicsQueueIndex() != device.getPresentationQueueIndex())
        {
            std::array<uint32_t, 2> queueIndices{
                device.getGraphicsQueueIndex(),
                device.getPresentationQueueIndex() };

            createInfo.imageSharingMode = vk::SharingMode::eConcurrent;
            createInfo.queueFamilyIndexCount = 2;
            createInfo.pQueueFamilyIndices = queueIndices.data();
        }

        return device.getDevice().createSwapchainKHRUnique(createInfo);

    }

    std::vector<VulkanImageView> createImageViews(const VulkanDevice& device,
        const vk::SwapchainKHR& swapChain,
        const VulkanSwapchainFormat& format)
    {
        std::vector<VulkanImageView> imageViews;

        // For each of the images in the swap chain, we need to create a new 'image view'.
        for (const vk::Image& image : device.getDevice().getSwapchainImagesKHR(swapChain))
        {
            VulkanImageView imageView{
                device.getDevice(),
                image,
                format.colorFormat,
                vk::ImageAspectFlagBits::eColor,
                1 };

            imageViews.push_back(std::move(imageView));
        }

        return imageViews;
    }
}

struct VulkanSwapchain::Internal
{
    const VulkanSwapchainFormat format;
    const vk::PresentModeKHR presentationMode;
    const vk::Extent2D extent;
    const vk::SurfaceTransformFlagBitsKHR transform;
    const vk::UniqueSwapchainKHR swapchain;
    const std::vector<VulkanImageView> imageViews;
    uint32_t                          imageCount;

    Internal(const VulkanPhysicalDevice& physicalDevice,
        const VulkanDevice& device,
        const VulkanSurface& surface)
        : format(::getFormat(physicalDevice, surface)),
        extent(::getExtent()),
        presentationMode(vk::PresentModeKHR::eMailbox),
        transform(vk::SurfaceTransformFlagBitsKHR::eIdentity),
        swapchain(::createSwapcain(physicalDevice, device, surface, extent, imageCount, vk::Format::eB8G8R8Srgb, presentationMode,transform)) 
    { }
};

VulkanSwapchain::VulkanSwapchain(const VulkanPhysicalDevice& physicalDevice, const VulkanDevice& device, const VulkanSurface& surface)
    : internal(mth::make_internal_ptr<Internal>(physicalDevice,device,surface))
{
}
    
const vk::SwapchainKHR& VulkanSwapchain::getSwapchain() const
{
    // TODO: insert return statement here
    return internal->swapchain.get();
}

const std::vector<VulkanImageView>& VulkanSwapchain::getImageViews() const
{
    return internal->imageViews;
}

