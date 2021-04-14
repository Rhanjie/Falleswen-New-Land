#ifndef FALLESWEN_SCENARIOMODE_H
#define FALLESWEN_SCENARIOMODE_H

#include <inttypes.h>
#include <vector>
#include <string>
#include <map>

#include <inttypes.h>

typedef uint32_t ScenarioVariable;

struct ScenarioVariableData
{
	static constexpr int32_t MaxStringSize = 256;
	static constexpr int32_t MaxVariableNameSize = 64;

	char String[MaxStringSize] = ""; // Data
	char Name[MaxVariableNameSize] = "";
	ScenarioVariable SelfReference = 0;

	// Objective
	int32_t Discovered = 0;
	ScenarioVariableData(ScenarioVariable self_reference = 0);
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

static const char* ScenarioObjectNames[ObjectName_Max]
{
	"empty",
	"cityHall",
	"woodCamp",
	"house",
	"barracks",
};

enum ScenarioResourceName
{
	ResourceName_Empty,
	ResourceName_Wood,
	ResourceName_Money,
	ResourceName_Stone,
	ResourceName_Max,
};

static const char* ScenarioResourceNames[ResourceName_Max]
{
	"empty",
	"wood",
	"money",
	"stone",
};

enum ScenarioActionType
{
	Action_Null,
	Action_UnlockBuilding,
	Action_AddResources,
	Action_OpenDialog,
	Action_Max,
};

static const char* ScenarioActionNames[Action_Max] =
{
	"None",
	"Unlock Building",
	"Add Resource",
	"Open Dialog",
};

struct ActionUnlockBuilding
{
	ScenarioActionType Type;
	ScenarioObjectName ObjectName;
};

struct ActionAddResources
{
	ScenarioActionType Type;
	ScenarioResourceName Resource;
	int32_t Amount;
};

struct ActionOpenDialog
{
	ScenarioActionType Type;
	ScenarioVariable String;
};

union ScenarioAction
{
	ScenarioActionType Type;
	ActionUnlockBuilding UnlockBuilding;
	ActionAddResources AddResources;
	ActionOpenDialog OpenDialog;
};

enum ScenarioConditionType
{
	Condition_Null,
	Condition_ObjectPlaced,
	Condition_ResourceAcquired,
	Condition_EnemyDefeated,
	Condition_ObjectiveCompleted,
	Condition_Max,
};

static const char* ScenarioConditionNames[Condition_Max] =
{
	"None",
	"Object Placed",
	"Resource Acquired",
	"Objective Completed",
	"Enemy Defeated",
};

struct ConditionPlaceAnObject
{
	ScenarioConditionType Type;
	ScenarioObjectName ObjectName;
};

struct ConditionGatherResources
{
	ScenarioConditionType Type;
	int32_t GatheredAmount;
	int32_t RequiredAmount;
	ScenarioResourceName Resource;
};

struct ConditionDefeatTheEnemy
{
	ScenarioConditionType Type;
	int32_t PlayerIndex;
};

union ScenarioCondition
{
	ScenarioConditionType Type;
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
	void Free();
	~StackAllocator();
};

struct ScenarioEvent
{
	static constexpr int32_t MaxNameLength = 32;
	char Name[MaxNameLength] = {};
	ScenarioCondition Condition = {};
	std::vector<ScenarioAction>Action;
};

class CustomScenario
{
public:
	CustomScenario();

	ScenarioVariable VariableReferenceCounter = 1;
	std::map<ScenarioVariable, ScenarioVariableData>Variables;
	//std::vector<ScenarioObjective>Objectives;
	std::vector<ScenarioEvent>Events;
	int32_t State = 0;

	ScenarioVariableData* GetVariable(ScenarioVariable variable);
#if 0
	void MakeDefaultScenario();
	void MakeTutorialScenario1();
	void MakeTutorialScenario2();
	ScenarioObjective*PushObjective(ScenarioConditionType condition);
#endif
	void LoadFromFile(const char* path);
	void Clear();
private:
	StackAllocator Stack = {};
#if 0
	void AddEmptyObjective(const char* details);
	void AddPlaceAnObjectObjective(const char* details, ScenarioObjectName object_name);
	void AddGatherResourcesObjective(const char* details, ScenarioResourceName resource_name, int32_t amount);;
	void AddObjectiveReward(ScenarioObjectName building_name);
#endif
};

#endif //FALLESWEN_SCENARIOMODE_H