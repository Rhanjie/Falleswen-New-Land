#pragma once
#include "../userInterface/UserInterface.h"

namespace Debug
{
	extern sf::Vector2f CursorPosition;

	struct DebugContext
	{
		Interface::UserInterface* UI = 0;
		std::string OutputStream;
		char TempStringBuffer[512] = {};
		Interface::CommandBuffer RenderCommands = {};
		uint64_t FrameCounter = 0;
	};

	// 1. FLOW CONTROL

	DebugContext* GetCurrentContext(void);
	void InitializeDebugContext(Interface::UserInterface& UI);
	void BeginFrame(void);
	void EndFrame(void);
	void Render(sf::RenderTarget& target);

	// 2. DRAWING

	void RenderLine(sf::Vector2f A, sf::Vector2f B, sf::Color color);
	void RenderTexturedQuad(sf::Vector2f position, sf::Vector2f size, const sf::Texture* texture, sf::Color color);
	void RenderText(sf::Vector2f position, const char* text);
	void RenderTextFormat(sf::Vector2f position, const char* format, ...);

	// 3. DEBUG STREAM

	void Print(const char* format, ...);

	// 4. GUI

	int32_t Begin(const char *name);
	void End(void);

	int32_t Button(const char* name);
	void CheckBox(const char* label, bool* value);
	void Text(const char* format, ...);
	void ScrollBarH(const char* label, float* value);
	void InputField(const char* label, std::string& buffer);

	void I32(int32_t* value, const char *label);

		// LAYOUT
		void BeginLine(void);
		void EndLine(void);
		//
	//
}