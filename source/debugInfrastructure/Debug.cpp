#include "Debug.h"

sf::Vector2f Debug::CursorPosition;
using namespace Debug;
static DebugContext *Context = 0;
DebugContext* Debug::GetCurrentContext()
{
	DebugContext* result = Context;
	return result;
}
#define DEFINE_LOCAL_CONTEXT DebugContext *context = GetCurrentContext()
#define PRINT_TO_TEMP_BUFFER(Context, Format, X) { va_list List; va_start(List, X); vsprintf(context->TempStringBuffer, Format, List); va_end(List); }

void Debug::InitializeDebugContext(Interface::UserInterface& UI)
{
	assert(Context == 0);
	Context = new DebugContext;
	Context->UI = &UI;
	Context->RenderCommands.Create();
}

#include <inttypes.h>

void Debug::BeginFrame()
{
	DEFINE_LOCAL_CONTEXT;
	context->FrameCounter++;
	Debug::Print("---DEBUG OUTPUT STREAM---\n");
	Debug::Print("DebugContext::FrameCounter=%lu\n", context->FrameCounter);
}

void Debug::EndFrame()
{
	DEFINE_LOCAL_CONTEXT;
	context->OutputStream.clear();
	context->RenderCommands.Flush();

	if (Begin("Variables"))
	{
		for (auto &It : context->Variables)
		{
			CheckBox(It.first.c_str(), &It.second.Value);
		}
		End();
	}
}

void Debug::Render(sf::RenderTarget& target)
{
	DEFINE_LOCAL_CONTEXT;
	Interface::CommandBuffer* buffer = &context->RenderCommands;
	Interface::CommandBuffer::Draw(target, buffer->Front(), buffer->End());
}

void Debug::Print(const char* format, ...)
{
	DEFINE_LOCAL_CONTEXT;
	PRINT_TO_TEMP_BUFFER(context, format, format);
	context->OutputStream.append(context->TempStringBuffer);
}

int32_t Debug::Begin(const char *name)
{
	DEFINE_LOCAL_CONTEXT;
	int32_t result = context->UI->BeginWindow(name, sf::FloatRect(325.0f, 55.0f, 450.0f, 280.0f),
		Interface::WindowStyle::Modal | Interface::WindowStyle::TitleBarButtons | Interface::WindowStyle::Resizable |
		Interface::WindowStyle::DebugFlag | Interface::WindowStyle::HideOnCreation | Interface::WindowStyle::Scrollable);
	return result;
}

void Debug::End()
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->EndWindow();
}

int32_t Debug::Button(const char* text)
{
	DEFINE_LOCAL_CONTEXT;
	int32_t result = context->UI->_Auto_Button(text);
	return result;
}

void Debug::CheckBox(const char* label, bool* value)
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->_Auto_Check_Box(label, value);
}

void Debug::Text(const char* format, ...)
{
	DEFINE_LOCAL_CONTEXT;
	PRINT_TO_TEMP_BUFFER(context, format, format);
	context->UI->_Auto_Text(context->TempStringBuffer);
}

void Debug::ScrollBarH(const char* label, float* value)
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->_Auto_ScrollBarH(label, value);
}

void Debug::InputField(const char* label, std::string& buffer)
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->_Auto_InputField(buffer, label);
}

int32_t  Debug::ComboBox(const char* name, const char** fields, int32_t count, int32_t index)
{
	DEFINE_LOCAL_CONTEXT;
	int32_t result =context->UI->_Auto_ComboBox(name, fields, count, index); 
	return result;
}

void Debug::I32(int32_t* value, const char* label)
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->_Auto_ValueI32(value, label);
}

void Debug::BeginLine()
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->BeginLine();
}

void Debug::EndLine()
{
	DEFINE_LOCAL_CONTEXT;
	context->UI->EndLine();
}

void Debug::RenderTexturedQuad(sf::Vector2f position, sf::Vector2f size, const sf::Texture* texture, sf::Color color)
{
	DEFINE_LOCAL_CONTEXT;
	context->RenderCommands.AddQuad(sf::FloatRect(position, size),
		color, 0);
}

bool Debug::GetBool(const char* name)
{
	DEFINE_LOCAL_CONTEXT;
	bool result = (bool)context->Variables[name].Value;
	return result;
}