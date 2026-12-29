#include "RE/B/BSShaderData.h"

#include "RE/B/BSLightingShaderMaterialBase.h"
#include "RE/B/BSLightingShaderProperty.h"
#include "RE/B/BSShaderTextureSet.h"

namespace RE
{
	void BSShaderData::SetupAlphaProperty(NiAlphaProperty* a_property) const
	{
		if (!a_property) {
			return;
		}

		// The game leaves the test function and sorting flags alone.
		auto flags = a_property->flags.flags;
		flags = static_cast<std::uint16_t>((flags & ~0x001E) | (alphaSrcBlendMode.underlying() << 1));
		flags = static_cast<std::uint16_t>((flags & ~0x01E0) | (alphaDestBlendMode.underlying() << 5));
		flags = static_cast<std::uint16_t>((flags & ~0x8201) |
										   (alphaBlend ? 0x0001 : 0) |
										   (alphaTest ? 0x0200 : 0) |
										   (enableEditorAlphaRef ? 0x8000 : 0));
		a_property->flags.flags = flags;
		a_property->alphaTestRef = alphaTestRef;
	}

	void BSShaderData::SetupTexturesLightingShader(BSLightingShaderProperty* a_property)
	{
		auto& current = static_cast<BSLightingShaderMaterialBase*>(a_property->material)->textureSet;
		if (current != textureSet) {
			// Install the new set before releasing the last reference to the old one.
			NiPointer<BSTextureSet> next{ textureSet };
			std::swap(current, next);
		}
		static_cast<BSLightingShaderMaterialBase*>(a_property->material)->textureClampMode = clampMode.get();
	}
}
