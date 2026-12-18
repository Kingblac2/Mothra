#include "VulkanImage.h"

namespace 
{

	vk::UniqueImageView createImageView(const vk::Device& device,
		const vk::Image& image,
		const vk::Format& format,
		const vk::ImageAspectFlags& aspectFlags,
		const uint32_t& mipLevels)
	{
		vk::ImageSubresourceRange subresourceRangeInfo{
			aspectFlags,
			0,
			mipLevels,
			0,
			1
		};

		vk::ImageViewCreateInfo createInfo{
			vk::ImageViewCreateFlags(),
			image,
			vk::ImageViewType::e2D,
			format,
			vk::ComponentMapping(),
			subresourceRangeInfo
		};

		return device.createImageViewUnique(createInfo);
	}
}

struct VulkanImageView::Internal
{
	const vk::UniqueImageView imageView;

	Internal(const vk::Device& device,
			 const vk::Image& image,
			 const vk::Format& format,
			 const vk::ImageAspectFlags& aspectFlags,
			 const uint32_t&  mipLevels)
		: imageView(::createImageView(device,image,format,aspectFlags,mipLevels)) { }
};

VulkanImageView::VulkanImageView(const vk::Device& device, const vk::Image& image, const vk::Format& format, const vk::ImageAspectFlags& aspectFlags, const uint32_t& mipLevels)
	:	internal(mth::make_internal_ptr<Internal>(device,image,format,aspectFlags,mipLevels))
{
}

const vk::ImageView& VulkanImageView::getImageViews() const
{
	return internal->imageView.get();
}
