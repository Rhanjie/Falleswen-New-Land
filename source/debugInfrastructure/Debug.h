#pragma once
#include "../userInterface/UserInterface.h"

namespace Debug
{
	extern sf::Vector2f CursorPosition;

	struct Variable
	{
		bool Value;
	};

	struct PerformanceCounter
	{
		int32_t SequenceNumber;
		const char* Name;
		float BeginTime;
		float EndTime;

		float GetDelta(void) const;

		sf::Color Color;
	};

	void BeginPerformanceCounter(const char *name);
	void EndPerformanceCounter();

	struct PerformanceSample
	{
		std::vector<PerformanceCounter>Counters;
		float Time;
		uint64_t Frame;
	};

	struct DebugContext
	{
		Interface::UserInterface* UI = 0;
		std::string OutputStream;
		char TempStringBuffer[512] = {};
		Interface::CommandBuffer RenderCommands = {};
		uint64_t FrameCounter = 0;
		std::map<std::string, Variable>Variables;

		sf::Clock Clock;
		std::vector<PerformanceCounter>Counters;
		
		double FrameBeginTime;
		double FrameEndTime;

		//
		sf::RenderTexture GraphTexture;
		std::vector<PerformanceSample>Samples;
		int32_t InPerfCounterBlock = false;
		
		bool GatherSamples = true;
		int32_t InspectedSample = -1;
		int32_t CurrentSample = -1;
		int32_t Zoom = 5;

		sf::RenderTarget* Target;

	};

	// 1. FLOW CONTROL

	DebugContext* GetCurrentContext();
	void InitializeDebugContext(Interface::UserInterface& UI, sf::RenderTarget *Target);
	void BeginFrame();
	void EndFrame();
	void Render(sf::RenderTarget& target);

	// 2. DRAWING

	void RenderLine(sf::Vector2f A, sf::Vector2f B, sf::Color color);
	void RenderTexturedQuad(sf::Vector2f position, sf::Vector2f size, const sf::Texture* texture, sf::Color color);
	void RenderText(sf::Vector2f position, const char* text);
	void RenderTextFormat(sf::Vector2f position, const char* format, ...);

	// 3. DEBUG STREAM

	void Print(const char* format, ...);

	// 4. GUI

	int32_t Begin(const char *name, float width = 450.0f);
	void End();

	int32_t Button(const char* name);
	void CheckBox(const char* label, bool* value);
	void Text(const char* format, ...);
	void ScrollBarH(const char* label, float* value);
	void InputField(const char* label, std::string& buffer);
	int32_t  ComboBox(const char* name, const char** fields, int32_t count, int32_t index);

	void I32(int32_t* value, const char *label);

		// LAYOUT
		void BeginLine();
		void EndLine();
		//
	//

	bool GetBool(const char *name);
}