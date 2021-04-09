#ifndef FALLESWEN_SCENARIOMODE_H
#define FALLESWEN_SCENARIOMODE_H

#include <inttypes.h>
#include <vector>
#include <string>

enum EventType
{
	EventType_Null,
	EventType_UnlockBuilding,
	EventType_SpawnUnit,
};

struct ScenarioEvent
{
	EventType Type;
};

enum ScenarioObjectiveCondition
{
	Condition_Null,
	Condition_PlaceAnObject,
	Condition_GatherResources,
	Condition_DefeatTheEnemy,
	Condition_Max,
};

enum ScenarioObjectName
{
	ObjectName_Empty,
	ObjectName_CityHall,
	ObjectName_WoodCamp,
	ObjectName_House,
	ObjectName_Barracks,
	ObjectName_Max,
};

enum ScenarioResourceName
{
	ResourceName_Empty,
	ResourceName_Wood,
	ResourceName_Money,
	ResourceName_Stone,
	ResourceName_Max,
};

static const char* ScenarioObjectNames[ObjectName_Max]
{
	"empty",
	"cityHall",
	"woodCamp",
	"house",
	"barracks",
};

static const char* ScenarioResourceNames[ResourceName_Max]
{
	"empty",
	"wood",
	"money",
	"stone",
};

static const char *ScenarioConditionNames[Condition_Max] =
{
	"Condition_Null",
	"Condition_PlaceAnObject",
	"Condition_GatherResources",
	"Condition_DefeatTheEnemy",
};

struct ObjectiveHeader
{
	ScenarioObjectiveCondition Condition;
	int32_t IsInitialized;
	int32_t IsAccomplished;
	ScenarioObjectName BuildingToUnlock;
	const char* Details;
	char DetailsFileName[16];
};

struct ConditionPlaceAnObject : ObjectiveHeader
{
	ScenarioObjectName ObjectName;
};

struct ConditionGatherResources : ObjectiveHeader
{
	int32_t GatheredAmount;
	int32_t RequiredAmount;
	ScenarioResourceName Resource;
	int32_t InitialAmount;
};

struct ConditionDefeatTheEnemy : ObjectiveHeader
{
	int32_t PlayerIndex;
};

union ScenarioObjective
{
	ObjectiveHeader Header;
	ConditionPlaceAnObject PlaceAnObject;
	ConditionGatherResources GatherResources;
	ConditionDefeatTheEnemy DefeatTheEnemy;

	void GetName(char* buffer, size_t buffer_size);
};

struct StackAllocator
{
	size_t Capacity = 0;
	size_t At = 0;
	uint8_t *Memory = 0;

	const char* PushString(const char* string);
	void Reserve(size_t capacity);
	void Free(void);
	~StackAllocator(void);
};

enum ScenarioMode
{
	Scenario_Edit,
	Scenario_Execute,
	Scenario_Completed,
};

class CustomScenario
{
public:
	CustomScenario(void);

	std::vector<ScenarioObjective>Objectives;
	int32_t State = 0;
	int32_t _ShouldExecute = 0;
	ScenarioMode Mode = Scenario_Edit;

	int32_t IsDescriptionDialogOpen = 0;
	int32_t UnlockBasicBuildingsAfterPlacingTheCityHall = 0;
	void MakeDefaultScenario(void);
	void MakeTutorialScenario1(void);
	void MakeTutorialScenario2(void);
	ScenarioObjective*PushObjective(ScenarioObjectiveCondition condition);
	void AddEmptyObjective(const char * details);
	void AddPlaceAnObjectObjective(const char * details, ScenarioObjectName object_name);
	void AddGatherResourcesObjective(const char * details, ScenarioResourceName resource_name, int32_t amount);;
	void AddObjectiveReward(ScenarioObjectName building_name);

	void LoadFromFile(const char* path);
	void Clear(void);

	ObjectiveHeader* GetObjectiveIfExist(void);
	ObjectiveHeader* GetObjectiveIfExist(int32_t index);
private:
	StackAllocator Stack = {};
};

#endif //FALLESWEN_SCENARIOMODE_H