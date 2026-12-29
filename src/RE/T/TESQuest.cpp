#include "RE/T/TESQuest.h"

#include "RE/B/BGSQuestObjective.h"

namespace RE
{
	BGSQuestObjective* TESQuest::GetObjective(std::uint32_t a_index) const noexcept
	{
		if (!objectiveTable.table) {
			return nullptr;
		}

		// The bucket holds an array index. The objective number is on the objective itself.
		auto bucket = a_index & objectiveTable.mask;
		while (true) {
			const auto& entry = objectiveTable.table[bucket];
			if (entry.index == 0xFFFF) {
				return nullptr;
			}
			const auto objective = objectives[entry.index];
			if (objective && objective->index == a_index) {
				return objective;
			}
			if (entry.next == 0xFFFF) {
				return nullptr;
			}
			bucket = entry.next;
		}
	}
}
