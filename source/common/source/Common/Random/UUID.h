#pragma once

#include <cstdint>

namespace common
{
	class UUID
	{
	public:
		UUID();
		UUID(uint32_t uuid);
		UUID(const UUID&) = default;

		operator uint32_t() const { return m_nUUID; }
	private:
		uint32_t m_nUUID;
	};
}