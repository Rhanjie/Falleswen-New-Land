#include "ScenarioMode.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

void ScenarioObjective::GetName(char* buffer, size_t buffer_size)
{
	switch (Header.Condition)
	{
		case Condition_Null:
		{
			sprintf(buffer, "Proceed With The Tutorial");
		} break;

		case Condition_PlaceAnObject:
		{
			sprintf(buffer, "Build A %s", ScenarioObjectNames[PlaceAnObject.ObjectName]);
		} break;

		case Condition_GatherResources:
		{
			sprintf(buffer, "Gather %i Amount of %s",
				GatherResources.RequiredAmount, ScenarioResourceNames[GatherResources.Resource]);
		} break;

		case Condition_DefeatTheEnemy:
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

void StackAllocator::Free(void)
{
	free(Memory);
	Memory = 0;
}

StackAllocator::~StackAllocator(void)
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

CustomScenario::CustomScenario(void)
{
	Mode = Scenario_Edit;
}

void CustomScenario::MakeDefaultScenario(void)
{
	assert(Objectives.size() == 0);
	PushObjective(Condition_DefeatTheEnemy);
	UnlockBasicBuildingsAfterPlacingTheCityHall = true;

	Mode = Scenario_Execute;
}

void CustomScenario::MakeTutorialScenario1(void)
{
	assert(Objectives.size() == 0);
	static constexpr char* Introduction =
		"Welcome to Falleswen: New Land\n"
		"In this tutorial you will be introduced to all of the basic gameplay mechanics.\n"
		"Your objective is displayed in the top-left corner.\n\n"
		"Press the proceed button to continue with the rest of the tutorial.";
	static constexpr char *AboutCityHall =
		"A city hall is ...\n"
		"\n";
	static constexpr char* AboutWoodcamp =
		"Try to gather at least 15 units of wood.\n";
	static constexpr char *AboutHouses = "";
	static constexpr char* AboutBarracks = "";

	AddEmptyObjective(Introduction);
	AddPlaceAnObjectObjective(AboutCityHall, ObjectName_CityHall);
	AddObjectiveReward(ObjectName_WoodCamp);
	AddGatherResourcesObjective(AboutWoodcamp, ResourceName_Wood, 15);
	AddObjectiveReward(ObjectName_House);
	AddPlaceAnObjectObjective(AboutHouses, ObjectName_House);
	AddObjectiveReward(ObjectName_Barracks);
	AddPlaceAnObjectObjective(AboutBarracks, ObjectName_Barracks);

	Mode = Scenario_Execute;
}

void CustomScenario::MakeTutorialScenario2(void)
{
	assert(Objectives.size() == 0);
	static constexpr char* Introduction1 =
		"Welcome to the advanced tutorial.\n"
		"Press the proceed button to continue with the rest of the tutorial.";
	static constexpr char* Introduction2 = "...";
	AddEmptyObjective(Introduction1);
	AddEmptyObjective(Introduction2);

	Mode = Scenario_Execute;
}

ScenarioObjective* CustomScenario::PushObjective(ScenarioObjectiveCondition condition)
{
	ScenarioObjective *objective = &Objectives.emplace_back();
	objective->Header.Condition = condition;
	return objective;
}

void CustomScenario::AddEmptyObjective(const char* details)
{
	ScenarioObjective *objective = (ScenarioObjective*)PushObjective(Condition_Null);
	objective->Header.Details = details;
}

void CustomScenario::AddPlaceAnObjectObjective(const char* details, ScenarioObjectName object_name)
{
	ConditionPlaceAnObject* objective = (ConditionPlaceAnObject*)PushObjective(Condition_PlaceAnObject);
	objective->Details = details;
	objective->ObjectName = object_name;
}

void CustomScenario::AddGatherResourcesObjective(const char *details, ScenarioResourceName resource_name, int32_t amount)
{
	ConditionGatherResources* objective = (ConditionGatherResources*)PushObjective(Condition_GatherResources);
	objective->Details = details;
	objective->Resource = resource_name;
	objective->RequiredAmount = amount;
}

void CustomScenario::AddObjectiveReward(ScenarioObjectName building_name)
{
	if (Objectives.size() > 0)
	{
		ScenarioObjective *objective = &Objectives.back();
		objective->Header.BuildingToUnlock = building_name;
	}
}

void CustomScenario::LoadFromFile(const char *path)
{
	Stack.Free();
	Stack.Reserve(0x100000); // 1MB
	Objectives.clear();
	State = 0;

	// ???

	Mode = Scenario_Execute;
}

void CustomScenario::Clear(void)
{
	Stack.Free();
	Objectives.clear();
	State = 0;
	IsDescriptionDialogOpen = 0;
	UnlockBasicBuildingsAfterPlacingTheCityHall = 0;
}

ObjectiveHeader* CustomScenario::GetObjectiveIfExist(void)
{
	ObjectiveHeader* result = 0;
	if (State < Objectives.size())
	{
		result = (ObjectiveHeader *)&Objectives[State];
	}
	return result;
}

ObjectiveHeader* CustomScenario::GetObjectiveIfExist(int32_t index)
{
	ObjectiveHeader* result = 0;
	if (index < Objectives.size())
	{
		result = (ObjectiveHeader*)&Objectives[index];
	}
	return result;
}