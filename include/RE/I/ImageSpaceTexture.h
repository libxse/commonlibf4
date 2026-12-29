#pragma once

namespace RE
{
	class NiTexture;

	namespace BSGraphics
	{
		enum class TextureAddressMode;
		enum class TextureFilterMode;
	}

	class ImageSpaceTexture
	{
	public:
		[[nodiscard]] std::int32_t GetRenderTarget() const noexcept { return renderTarget; }

		void SetRenderTarget(std::int32_t a_target) noexcept
		{
			renderTarget = a_target;
			texture = nullptr;
			depthBuffer = -1;
			stencilBuffer = -1;
		}

		void SetFilterMode(BSGraphics::TextureFilterMode a_mode) noexcept { filterMode = a_mode; }

		void Reset() noexcept
		{
			SetRenderTarget(-1);
			filterMode = {};
			clampMode = {};
		}

		void Assign(const ImageSpaceTexture& a_rhs) noexcept
		{
			// The target acquisition belongs to this instance.
			forceAniso = a_rhs.forceAniso;
			texture = a_rhs.texture;
			renderTarget = a_rhs.renderTarget;
			depthBuffer = a_rhs.depthBuffer;
			stencilBuffer = a_rhs.stencilBuffer;
			filterMode = a_rhs.filterMode;
			clampMode = a_rhs.clampMode;
		}

		// members
		bool                           forceAniso;      // 00
		NiTexture*                     texture;         // 08
		std::int32_t                   renderTarget;    // 10
		std::int32_t                   depthBuffer;     // 14
		std::int32_t                   stencilBuffer;   // 18
		BSGraphics::TextureFilterMode  filterMode;      // 1C
		BSGraphics::TextureAddressMode clampMode;       // 20
		bool                           acquiredTarget;  // 24
	};
	static_assert(sizeof(ImageSpaceTexture) == 0x28);
}
