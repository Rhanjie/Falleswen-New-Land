#ifndef FALLESWEN_SCENARIOMODE_H
#define FALLESWEN_SCENARIOMODE_H

#include <inttypes.h>
#include <vector>
#include <string>
#include <map>
#include <array>

#include <inttypes.h>
#include "RTTI.h"

typedef uint32_t ScenarioVariable;

struct MapPosition
{
	int32_t x;
	int32_t y;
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
	ResourceName_Wood,
	ResourceName_Money,
	ResourceName_Stone,
	ResourceName_Max,
};

static const char* ScenarioResourceNames[ResourceName_Max]
{
	"wood",
	"money",
	"stone",
};

typedef int32_t ScenarioActionType_Int32;
typedef int32_t ScenarioConditionType_Int32;

struct ActionUnlockBuilding
{
	ScenarioActionType_Int32 Type;
	ScenarioObjectName ObjectName;
};

struct ActionAddResources
{
	ScenarioActionType_Int32 Type;
	ScenarioResourceName Resource;
	int32_t Amount;
};

struct ActionOpenDialog
{
	ScenarioActionType_Int32 Type;
	ScenarioVariable String;
};

struct ActionCompleteObjective
{
	ScenarioActionType_Int32 Type;
};

struct ConditionPlaceAnObject
{
	ScenarioConditionType_Int32 Type;
	ScenarioObjectName ObjectName;
};

struct ConditionGatherResources
{
	ScenarioConditionType_Int32 Type;
	int32_t RequiredAmount;
	ScenarioResourceName Resource;
};

struct ConditionDefeatTheEnemy
{
	ScenarioConditionType_Int32 Type;
	int32_t PlayerIndex;
	int32_t EnemyIndex;
};

struct ConditionTest
{
	ScenarioConditionType_Int32 Type;
	int32_t A;
	int32_t B;
	int32_t C;
	int32_t ABCD;

	ScenarioResourceName Name;
};

struct ActionCreateObject
{
	ScenarioActionType_Int32 type;
	int32_t player_index;
	ScenarioObjectName name;
	MapPosition position;
};

#include "../EventSystem/ScenarioMode_Types.h"
#define FORMAT(...)

union ScenarioCondition
{
	ScenarioConditionType    Type;               FORMAT("None")
	ConditionPlaceAnObject   ObjectPlaced;       FORMAT("Place $ObjectName")
	ConditionGatherResources GatherResources;    FORMAT("Gather $RequiredAmount of $Resource")
	ConditionDefeatTheEnemy  DefeatTheEnemy;     FORMAT("Defeat The Enemy $EnemyIndex")
	ConditionTest            Test;			     FORMAT("$ABCD Test $C ing $B")
};

union ScenarioAction
{
	ScenarioActionType      Type;			     FORMAT("None")
	ActionUnlockBuilding    UnlockBuilding;      FORMAT("Unlock $ObjectName")
	ActionAddResources      AddResources;        FORMAT("Add $Amount of $Resource")
	ActionOpenDialog        OpenDialog;          FORMAT("Open Dialog")
	ActionCompleteObjective CompleteObjective;   FORMAT("Complete Objective")
	ActionCreateObject      CreateObject;        FORMAT("Create $name for player $player_index at $position")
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

enum EventExecutionType
{
	EventExecution_Once,
	EventExecution_LoopAction,
	EventExecution_LoopCondition,
};

struct ObjectiveRequirement
{
	std::string description;
};

struct ScenarioEvent
{
	int32_t Active = 1;	
	static constexpr int32_t MaxNameLength = 64;
	char Name[MaxNameLength] = {};
	//ScenarioCondition Condition = {};
	std::vector<ScenarioCondition>Conditions;
	std::vector<ScenarioAction>Action;
	EventExecutionType ExecutionType;

	char TempName[MaxNameLength] = ""; // name buffer for editor

	// editor
	int32_t EditorViewNodeState = 0;
	int32_t ActionsNodeState = 0;
	int32_t ConditionsNodeState = 0;
};

struct ScenarioObjective
{
	static constexpr int32_t MaxNameSize = 64;
	static constexpr int32_t MaxDescriptionSize = 1024;

	char Name[MaxNameSize] = "New Objective";

	char Description[MaxDescriptionSize] = "Objective Description";
	char RequirementDesc[MaxNameSize];

	int32_t ShowNotification = 1;

	int32_t Active = 1;
	int32_t Completed = 0;
	int32_t AccumulatedResources[ResourceName_Max] = {};
	int32_t ShowProgress = 0;
	ScenarioResourceName ProgressResource = ResourceName_Wood;

	int32_t InitializationNodeCollapsed;
	int32_t CompletedNodeCollapsed;

	// events
	ScenarioCondition Requirement;
	std::vector<ScenarioEvent>Events;
	std::vector<ScenarioAction>CompleteActions;

	// editor
	int32_t EditorViewNodeState = 0;
	int32_t CompleteActionsNodeState = 0;
	int32_t EventsNodeState = 0;

	float DescriptionScroll = 0.0f;
	float NameScroll = 0.0f;
};

class CustomScenario
{
public:
	CustomScenario();

	std::array<bool, ObjectName_Max> BuildingAvailability;
	int32_t InitialResourceAmounts[ResourceName_Max] = {};
	bool StartWithCityHall = 1;

	std::vector<ScenarioObjective>Objectives;

	void LoadFromFile(const char* path);
	void Clear();

	int32_t ActiveObjectiveIndex = 0;
	ScenarioObjective* GetActiveObjectiveOrNull(void);
private:
	StackAllocator Stack = {};
};

#endif //FALLESWEN_SCENARIOMODE_H