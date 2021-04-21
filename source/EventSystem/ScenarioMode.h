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

enum ScenarioActionType;
enum ScenarioConditionType;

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

struct ActionCompleteObjective
{
	ScenarioActionType Type;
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
	int32_t EnemyIndex;
};

struct ConditionTest
{
	ScenarioConditionType Type;
	int32_t A;
	int32_t B;
	int32_t C;
	int32_t ABCD;

	ScenarioResourceName Name;
};

#include "../EventSystem/ScenarioMode_Types.h"

// NOTE format macro: the $ identifiers will be replaced with offset into the member table at build time
#define FORMAT(...)

union ScenarioCondition
{
	ScenarioConditionType Type;               FORMAT("New Conditionn")
	ConditionPlaceAnObject ObjectPlaced;      FORMAT("Place $ObjectName")
	ConditionGatherResources GatherResources; FORMAT("Gather $RequiredAmount of $Resource")
	ConditionDefeatTheEnemy DefeatTheEnemy;   FORMAT("Defeat The Enemy $EnemyIndex")
	ConditionTest Test;					      FORMAT("$ABCD Test $C ing $B")
};

union ScenarioAction
{
	ScenarioActionType Type;			       FORMAT("New Action")
	ActionUnlockBuilding UnlockBuilding;       FORMAT("Unlock $ObjectName")
	ActionAddResources AddResources;           FORMAT("Add $Amount of $Resource")
	ActionOpenDialog OpenDialog;               FORMAT("Open Dialog")
	ActionCompleteObjective CompleteObjective; FORMAT("Complete Objective")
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

struct ScenarioEvent
{
	int32_t Active = 1;	
	static constexpr int32_t MaxNameLength = 64;
	char Name[MaxNameLength] = {};
	ScenarioCondition Condition = {};
	std::vector<ScenarioAction>Action;
	EventExecutionType ExecutionType;

	char TempName[MaxNameLength] = ""; // name buffer for editor

	// editor
	int32_t EditorViewNodeState = 0;
};

struct ScenarioObjective
{
	static constexpr int32_t MaxNameSize = 64;
	static constexpr int32_t MaxDescriptionSize = 128;
	char Name[MaxNameSize] = "New Objective";
	char Description[MaxDescriptionSize] = "Objective Description";
	int32_t Active = 1;
	int32_t Completed = 0;
	int32_t Progress[ResourceName_Max] = {};
	int32_t ShowProgress = 0;
	ScenarioResourceName ProgressResource = ResourceName_Wood;
	std::vector<ScenarioEvent>Events;

	// editor
	int32_t EditorViewNodeState = 0;
};

class CustomScenario
{
public:
	CustomScenario();

	std::array<bool, ObjectName_Max> BuildingAvailability;
	int32_t InitialResourceAmounts[ResourceName_Max] = {};
	bool StartWithCityHall = 1;
	
	ScenarioVariable VariableReferenceCounter = 1;
	std::map<ScenarioVariable, ScenarioVariableData>Variables;
	//std::vector<ScenarioEvent>Events;
	std::vector<ScenarioObjective>Objectives;

	ScenarioVariableData* GetVariable(ScenarioVariable variable);

	void LoadFromFile(const char* path);
	void Clear();

	const char* GetCString(ScenarioVariable variable);
private:
	StackAllocator Stack = {};
};

#endif //FALLESWEN_SCENARIOMODE_H