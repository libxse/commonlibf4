#include "RE/C/Calendar.h"

namespace RE
{
	float Calendar::GetCurrentGameTime() const noexcept
	{
		return gameDaysPassed ? gameDaysPassed->GetValue() : 1.0F;
	}

	std::int32_t Calendar::GetGameDay() const noexcept
	{
		return gameDay ? static_cast<std::int32_t>(gameDay->GetValue()) : 17;
	}

	std::uint32_t Calendar::GetGameDaysPassed() const noexcept
	{
		return static_cast<std::uint32_t>(GetCurrentGameTime());
	}

	float Calendar::GetGameHour() const noexcept
	{
		return gameHour ? gameHour->GetValue() : 12.0F;
	}

	std::uint32_t Calendar::GetGameYear() const noexcept
	{
		return gameYear ? static_cast<std::uint32_t>(gameYear->GetValue()) : 77;
	}

	float Calendar::GetHoursPassed() const noexcept
	{
		return GetCurrentGameTime() * 24.0F;
	}

	std::uint32_t Calendar::GetMonth() const noexcept
	{
		return gameMonth ? static_cast<std::uint32_t>(gameMonth->value) : 8;
	}
}
