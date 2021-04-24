#include "ScenarioMode.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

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
	for (int32_t index = 0; index < BuildingAvailability.size(); index++)
	{
		BuildingAvailability[index] = true;
	}
}

void CustomScenario::LoadFromFile(const char *path)
{
	Stack.Free();
	Stack.Reserve(0x100000); // 1MB

	// ???
}

void CustomScenario::Clear()
{
	Stack.Free();
}

ScenarioObjective *CustomScenario::GetActiveObjectiveOrNull(void)
{
	ScenarioObjective* result = 0;
	if (ActiveObjectiveIndex >= 0 && ActiveObjectiveIndex < Objectives.size())
	{
		result = &Objectives[ActiveObjectiveIndex];
	}
	return result;
}