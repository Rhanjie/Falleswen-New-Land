#include "ScenarioMode.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void ScenarioCondition::GetName(char* buffer, size_t buffer_size)
{
	switch (Type)
	{
		case Condition_Null:
		{
			sprintf(buffer, "Empty");
		} break;

		case Condition_ObjectPlaced:
		{
			sprintf(buffer, "Build A %s", ScenarioObjectNames[PlaceAnObject.ObjectName]);
		} break;

		case Condition_ResourceAcquired:
		{
			sprintf(buffer, "Gather %i Amount of %s",
				GatherResources.RequiredAmount, ScenarioResourceNames[GatherResources.Resource]);
		} break;

		case Condition_EnemyDefeated:
		{
			sprintf(buffer, "Defeat The Enemy");
		} break;

		default:
			assert(0);
	}
}

void StackAllocator::Reserve(size_t capacity)
{
	assert(!Memory);
	Capacity = capacity;
	Memory = (uint8_t*)malloc(Capacity);
	memset(Memory, 0, Capacity);
}

void StackAllocator::Free()
{
	free(Memory);
	Memory = 0;
}

StackAllocator::~StackAllocator()
{
	free(Memory);
}

const char* StackAllocator::PushString(const char* string)
{
	size_t length = strlen(string);
	assert(At + length < Capacity);
	const char* result = (const char*)Memory + At;
	At += length;
	return result;
}

CustomScenario::CustomScenario()
{

}

#if 0
void CustomScenario::MakeDefaultScenario()
{
	assert(Objectives.size() == 0);
	PushObjective(Condition_EnemyDefeated);
}

void CustomScenario::MakeTutorialScenario1()
{
	assert(Objectives.size() == 0);
	static const char* Introduction =
		"Welcome to Falleswen: New Land\n"
		"In this tutorial you will be introduced to all of the basic gameplay mechanics.\n"
		"Your objective is displayed in the top-left corner.\n\n"
		"Press the proceed button to continue with the rest of the tutorial.";
	static const char *AboutCityHall =
		"A city hall is ...\n"
		"\n";
	static const char* AboutWoodcamp =
		"Try to gather at least 15 units of wood.\n";
	static const char *AboutHouses = "";
	static const char* AboutBarracks = "";

	AddEmptyObjective(Introduction);
	AddPlaceAnObjectObjective(AboutCityHall, ObjectName_CityHall);
	AddObjectiveReward(ObjectName_WoodCamp);
	AddGatherResourcesObjective(AboutWoodcamp, ResourceName_Wood, 15);
	AddObjectiveReward(ObjectName_House);
	AddPlaceAnObjectObjective(AboutHouses, ObjectName_House);
	AddObjectiveReward(ObjectName_Barracks);
	AddPlaceAnObjectObjective(AboutBarracks, ObjectName_Barracks);
}

void CustomScenario::MakeTutorialScenario2()
{
	assert(Objectives.size() == 0);
	static const char* Introduction1 =
		"Welcome to the advanced tutorial.\n"
		"Press the proceed button to continue with the rest of the tutorial.";
	static const char* Introduction2 = "...";
	AddEmptyObjective(Introduction1);
	AddEmptyObjective(Introduction2);
}

#if 0
ScenarioObjective* CustomScenario::PushObjective(ScenarioConditionType condition)
{
	ScenarioObjective *objective = &Objectives.emplace_back();
	objective->Condition.Type = condition;
	return objective;
}

void CustomScenario::AddEmptyObjective(const char* details)
{
	ScenarioCondition *objective = (ScenarioCondition*)PushObjective(Condition_Null);
	//objective->Details = details;
}

void CustomScenario::AddPlaceAnObjectObjective(const char* details, ScenarioObjectName object_name)
{
	ConditionPlaceAnObject* objective = (ConditionPlaceAnObject*)PushObjective(Condition_ObjectPlaced);
	//objective->Details = details;
	objective->ObjectName = object_name;
}

void CustomScenario::AddGatherResourcesObjective(const char *details, ScenarioResourceName resource_name, int32_t amount)
{
	ConditionGatherResources* objective = (ConditionGatherResources*)PushObjective(Condition_ResourceAcquired);
	//objective->Details = details;
	objective->Resource = resource_name;
	objective->RequiredAmount = amount;
}

void CustomScenario::AddObjectiveReward(ScenarioObjectName building_name)
{
#if 0
	if (Objectives.size() > 0)
	{
		ScenarioObjective *objective = &Objectives.back();
		objective->Header.BuildingToUnlock = building_name;
	}
#endif
}

#endif
#endif

void CustomScenario::LoadFromFile(const char *path)
{
	Stack.Free();
	Stack.Reserve(0x100000); // 1MB
	State = 0;

	// ???
}

void CustomScenario::Clear()
{
	Stack.Free();
	State = 0;
}

ScenarioVariableData* CustomScenario::GetVariable(ScenarioVariable variable)
{
	ScenarioVariableData* result = 0;
	if (Variables.find(variable) != Variables.end())
	{
		result = &Variables[variable];
	}
	return result;
}