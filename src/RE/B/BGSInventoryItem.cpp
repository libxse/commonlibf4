#include "RE/B/BGSInventoryItem.h"

namespace RE
{
	std::uint32_t BGSInventoryItem::GetCount() const noexcept
	{
		std::uint32_t count = 0;
		for (auto iter = stackData.get(); iter; iter = iter->nextStack.get()) {
			count += iter->GetCount();
		}
		return count;
	}

	std::uint32_t BGSInventoryItem::GetEquippedCount() const noexcept
	{
		std::uint32_t count = 0;
		for (auto stack = stackData.get(); stack; stack = stack->nextStack.get()) {
			// One stack can occupy more than one equip slot.
			const auto slots = stack->flags.underlying() & std::to_underlying(Stack::Flag::kSlotMask);
			count += std::popcount(static_cast<unsigned>(slots));
		}
		return count;
	}

	bool BGSInventoryItem::IsAnyStackFlagged(Stack::Flag a_flag) const noexcept
	{
		for (auto stack = stackData.get(); stack; stack = stack->nextStack.get()) {
			if (stack->flags.any(a_flag)) {
				return true;
			}
		}
		return false;
	}
}
