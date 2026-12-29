#pragma once

#include "RE/B/BGSMessageIcon.h"
#include "RE/B/BGSModelMaterialSwap.h"
#include "RE/B/BaseFormComponent.h"
#include "RE/S/SEX.h"
#include "RE/T/TESIcon.h"
#include "RE/T/TESModelRDT.h"

namespace RE
{
	class __declspec(novtable) TESBipedModelForm :
		public BaseFormComponent  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESBipedModelForm };
		static constexpr auto VTABLE{ VTABLE::TESBipedModelForm };

		[[nodiscard]] BGSModelMaterialSwap* GetWorldModelForSex(SEX a_sex) noexcept
		{
			if (a_sex == SEX::kFemale && !worldModel[1].model.empty()) {
				return &worldModel[1];
			}
			return &worldModel[0];
		}

		// members
		BGSModelMaterialSwap worldModel[2];       // 008
		TESIcon              inventoryIcon[2];    // 088
		BGSMessageIcon       messageIcon[2];      // 0A8
		TESModelRDT          constraintTemplate;  // 0D8
	};
	static_assert(sizeof(TESBipedModelForm) == 0x108);
}
