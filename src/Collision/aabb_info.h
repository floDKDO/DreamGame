#pragma once

#include "aabb.h"
#include "Common/constants.h"

#include <optional>

struct AABBInfo
{
	std::size_t mesh_res_id_ = constants::undef_res_id_;
	std::optional<AABB> aabb_ = std::nullopt;
};