#include "RTTI.h"

#include <stddef.h>

// Members
static const RTTI::StructMember ActionAddResources_RTTI_Members[] = 
{
	{"Type", offsetof(ActionAddResources,Type), RTTI::Type_ScenarioActionType},
	{"Resource", offsetof(ActionAddResources,Resource), RTTI::Type_ScenarioResourceName},
	{"Amount", offsetof(ActionAddResources,Amount), RTTI::Type_int32_t},
};
static const RTTI::StructMember ActionCompleteObjective_RTTI_Members[] = 
{
	{"Type", offsetof(ActionCompleteObjective,Type), RTTI::Type_ScenarioActionType},
};
static const RTTI::StructMember ActionOpenDialog_RTTI_Members[] = 
{
	{"Type", offsetof(ActionOpenDialog,Type), RTTI::Type_ScenarioActionType},
	{"String", offsetof(ActionOpenDialog,String), RTTI::Type_ScenarioVariable},
};
static const RTTI::StructMember ActionUnlockBuilding_RTTI_Members[] = 
{
	{"Type", offsetof(ActionUnlockBuilding,Type), RTTI::Type_ScenarioActionType},
	{"ObjectName", offsetof(ActionUnlockBuilding,ObjectName), RTTI::Type_ScenarioObjectName},
};
static const RTTI::StructMember ConditionDefeatTheEnemy_RTTI_Members[] = 
{
	{"Type", offsetof(ConditionDefeatTheEnemy,Type), RTTI::Type_ScenarioConditionType},
	{"PlayerIndex", offsetof(ConditionDefeatTheEnemy,PlayerIndex), RTTI::Type_int32_t},
	{"EnemyIndex", offsetof(ConditionDefeatTheEnemy,EnemyIndex), RTTI::Type_int32_t},
};
static const RTTI::StructMember ConditionGatherResources_RTTI_Members[] = 
{
	{"Type", offsetof(ConditionGatherResources,Type), RTTI::Type_ScenarioConditionType},
	{"GatheredAmount", offsetof(ConditionGatherResources,GatheredAmount), RTTI::Type_int32_t},
	{"RequiredAmount", offsetof(ConditionGatherResources,RequiredAmount), RTTI::Type_int32_t},
	{"Resource", offsetof(ConditionGatherResources,Resource), RTTI::Type_ScenarioResourceName},
};
static const RTTI::StructMember ConditionPlaceAnObject_RTTI_Members[] = 
{
	{"Type", offsetof(ConditionPlaceAnObject,Type), RTTI::Type_ScenarioConditionType},
	{"ObjectName", offsetof(ConditionPlaceAnObject,ObjectName), RTTI::Type_ScenarioObjectName},
};
static const RTTI::StructMember ConditionTest_RTTI_Members[] = 
{
	{"Type", offsetof(ConditionTest,Type), RTTI::Type_ScenarioConditionType},
	{"A", offsetof(ConditionTest,A), RTTI::Type_int32_t},
	{"B", offsetof(ConditionTest,B), RTTI::Type_int32_t},
	{"C", offsetof(ConditionTest,C), RTTI::Type_int32_t},
	{"ABCD", offsetof(ConditionTest,ABCD), RTTI::Type_int32_t},
	{"Name", offsetof(ConditionTest,Name), RTTI::Type_ScenarioResourceName},
};
 // ScenarioCondition
static const RTTI::StructInfo ScenarioCondition_RTTI[] ={
{"ScenarioConditionType",0,0,"New Conditionn"},
{"ConditionPlaceAnObject",ConditionPlaceAnObject_RTTI_Members,2,"Place $1"},
{"ConditionGatherResources",ConditionGatherResources_RTTI_Members,4,"Gather $2 of $3"},
{"ConditionDefeatTheEnemy",ConditionDefeatTheEnemy_RTTI_Members,3,"Defeat The Enemy $2"},
{"ConditionTest",ConditionTest_RTTI_Members,6,"$4 Test $3 ing $2"},
};

enum ScenarioConditionType
{
ScenarioCondition_Null,
ScenarioCondition_ObjectPlaced,
ScenarioCondition_GatherResources,
ScenarioCondition_DefeatTheEnemy,
ScenarioCondition_Test,
ScenarioCondition_Max,
};

static int32_t ScenarioCondition_RTTI_TypeCount = 5;
 // ScenarioAction
static const RTTI::StructInfo ScenarioAction_RTTI[] ={
{"ScenarioActionType",0,0,"New Action"},
{"ActionUnlockBuilding",ActionUnlockBuilding_RTTI_Members,2,"Unlock $1"},
{"ActionAddResources",ActionAddResources_RTTI_Members,3,"Add $2 of $1"},
{"ActionOpenDialog",ActionOpenDialog_RTTI_Members,2,"Open Dialog"},
{"ActionCompleteObjective",ActionCompleteObjective_RTTI_Members,1,"Complete Objective"},
};

enum ScenarioActionType
{
ScenarioAction_Null,
ScenarioAction_UnlockBuilding,
ScenarioAction_AddResources,
ScenarioAction_OpenDialog,
ScenarioAction_CompleteObjective,
ScenarioAction_Max,
};

static int32_t ScenarioAction_RTTI_TypeCount = 5;
