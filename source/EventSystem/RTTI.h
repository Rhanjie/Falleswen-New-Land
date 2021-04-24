#pragma once
#include <inttypes.h>

#define EDITOR_TYPE(Name)

namespace RTTI
{
	enum Type
	{
		Type_None,
		Type_int32_t,
		Type_ScenarioResourceName,
		Type_ScenarioVariable,
		Type_ScenarioObjectName,
		Type_ScenarioActionType,
		Type_ScenarioConditionType,
		Type_MapPosition,
		Type_ScenarioObjective,
		Type_Max,
	};

	struct StructMember
	{
		const char* name;
		size_t offset;
		Type type;
	};

	struct StructInfo
	{
		const char* name;
		const StructMember* members;
		int32_t member_count;
		const char* format;
	};
}