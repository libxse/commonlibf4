#include "RE/B/BSScript_StackFrame.h"

#include "RE/B/BSScript_Internal_IFunction.h"
#include "RE/B/BSScript_Internal_Stack.h"

namespace RE
{
	namespace BSScript
	{
		std::uint32_t StackFrame::GetPageForFrame() const
		{
			return parent->GetPageForFrame(this);
		}

		std::optional<std::uint32_t> StackFrame::GetSourceLine() const
		{
			if (!owningFunction || owningFunction->GetIsNative()) {
				return std::nullopt;
			}

			std::uint32_t line;
			if (!owningFunction->TranslateIPToLineNumber(ip, line)) {
				return std::nullopt;
			}
			return line;
		}

		Variable& StackFrame::GetStackFrameVariable(std::uint32_t a_index, std::uint32_t a_pageHint) const
		{
			return parent->GetStackFrameVariable(this, a_index, a_pageHint);
		}
	}
}
