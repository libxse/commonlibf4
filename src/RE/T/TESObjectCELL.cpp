#include "RE/T/TESObjectCELL.h"

#include "RE/B/BGSLightingTemplate.h"
#include "RE/E/EXTERIOR_DATA.h"
#include "RE/E/ExtraCellWaterType.h"
#include "RE/E/ExtraDataList.h"
#include "RE/T/TESObjectREFR.h"
#include "RE/T/TESWorldSpace.h"

namespace RE
{
	namespace
	{
		constexpr std::uint32_t kInheritAmbient = 1u << 0;
		constexpr std::uint32_t kInheritDirectional = 1u << 1;
	}

	void TESObjectCELL::ForEachReference(std::function<BSContainer::ForEachResult(TESObjectREFR*)> a_callback)
	{
		const BSAutoLock locker(spinLock);
		for (const auto& ref : references) {
			if (ref && a_callback(ref.get()) == BSContainer::ForEachResult::kStop) {
				break;
			}
		}
	}

	void TESObjectCELL::ForEachReferenceInRange(const NiPoint3& a_origin, float a_radius, std::function<BSContainer::ForEachResult(TESObjectREFR*)> a_callback)
	{
		const float squaredRadius = a_radius * a_radius;
		ForEachReference([&](TESObjectREFR* a_ref) {
			const auto distance = a_origin.GetSquaredDistance(a_ref->GetPosition());
			if (distance <= squaredRadius)
				return a_callback(a_ref);

			return BSContainer::ForEachResult::kContinue;
		});
	}

	EXTERIOR_DATA* TESObjectCELL::GetCoordinates() const
	{
		return IsExterior() ? cellData.exterior : nullptr;
	}

	INTERIOR_DATA* TESObjectCELL::GetInteriorData() const noexcept
	{
		return IsInterior() ? cellData.interior : nullptr;
	}

	NiColor TESObjectCELL::GetDirectionalLightColor() const noexcept
	{
		const auto interior = GetInteriorData();
		if (!interior) {
			return {};
		}

		const auto     color = (interior->lightingTemplateInheritanceFlags & kInheritDirectional) && lightingTemplate ? lightingTemplate->data.directional : interior->directional;
		constexpr auto scale = 1.0F / 255.0F;
		return { (color & 0xFF) * scale, ((color >> 8) & 0xFF) * scale, ((color >> 16) & 0xFF) * scale };
	}

	std::uint32_t TESObjectCELL::GetDirectionalAmbientPackedColor(BGSDirectionalAmbientLightingColors::ColorIndex a_index) const noexcept
	{
		const auto interior = GetInteriorData();
		if (!interior) {
			return 0;
		}
		if ((interior->lightingTemplateInheritanceFlags & kInheritAmbient) && lightingTemplate) {
			return lightingTemplate->GetDirectionalAmbientPackedColor(a_index);
		}
		return interior->directionalAmbientLightingColors.GetPackedColor(a_index);
	}

	float TESObjectCELL::GetDirectionalAmbientFresnel() const noexcept
	{
		const auto interior = GetInteriorData();
		if (!interior) {
			return 1.0F;
		}
		if ((interior->lightingTemplateInheritanceFlags & kInheritAmbient) && lightingTemplate) {
			return lightingTemplate->GetDirectionalAmbientFresnel();
		}
		return interior->directionalAmbientLightingColors.fresnelPower;
	}

	TESWaterForm* TESObjectCELL::GetWaterType() const noexcept
	{
		const auto xWater = extraList ? extraList->GetByType<ExtraCellWaterType>() : nullptr;
		auto       water = xWater ? xWater->water : nullptr;
		if (!water) {
			water = IsExterior() && worldSpace ? worldSpace->GetWaterType() : nullptr;
			if (!water) {
				static REL::Relocation<TESWaterForm**> defaultWater{ ID::TESObjectCELL::DefaultWater };
				water = *defaultWater;
			}
		}

		return water;
	}
}
