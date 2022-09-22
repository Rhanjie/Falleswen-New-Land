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

#define M_PI 3.14159265358979323846

static float lerp(float a, float b, float t) {
	float result = t <= 0.0f ? a :
		t >= 1.0f ? b :
		(a * (1.0f - t) + b * t);

	return result;
}

static sf::Color LerpColor(sf::Color A, sf::Color B, float t)
{
	sf::Color result(
		lerp(A.r, B.r, t),
		lerp(A.g, B.g, t),
		lerp(A.b, B.b, t),
		lerp(A.a, B.a, t));
	return result;
}

static sf::Color Blink(sf::Color A, sf::Color B, float t)
{
	sf::Color result = LerpColor(A, B, fabsf(sinf(t * M_PI)));
	return result;
}

#define GetArraySize(Pointer) (sizeof(Pointer) / sizeof(*Pointer))

void Debug::InitializeDebugContext(Interface::UserInterface& UI, sf::RenderTarget *Target)
{
	assert(Context == 0);
	Context = new DebugContext;
	Context->UI = &UI;
	Context->RenderCommands.Create();
	Context->Target = Target;

	Context->Samples.resize(256);
	Context->GraphTexture.create(Context->Samples.size(), 250.0f);
	Context->GraphTexture.clear(sf::Color::White);
}

#include <inttypes.h>

static float GetElapsedTime(void)
{
	DEFINE_LOCAL_CONTEXT;
	float result = context->Clock.getElapsedTime().asSeconds();
	return result;
}

void Debug::BeginFrame()
{
	DEFINE_LOCAL_CONTEXT;
	context->FrameCounter++;
	Debug::Print("---DEBUG OUTPUT STREAM---\n");
	Debug::Print("DebugContext::FrameCounter=%lu\n", context->FrameCounter);
	context->FrameBeginTime = GetElapsedTime();
}

static sf::Color GetColor(int32_t index)
{
	static const sf::Color Colors[] =
	{
            sf::Color::Yellow,
			sf::Color::Red,
			sf::Color::Magenta,
			sf::Color::Blue,
			sf::Color::Green,
			sf::Color::Cyan,
			sf::Color::White,
			sf::Color(255,165,0)
	};
	sf::Color result = Colors[index % (sizeof(Colors) / sizeof(*Colors))];
	return result;
}

float PerformanceCounter::GetDelta(void) const
{
	float result = EndTime - BeginTime;
	return result;
}

static void Sort(std::vector<PerformanceCounter>* counters)
{
	enum SortOrder
	{
		Order_Time,
		Order_Execution,
		Order_Max,
	};
	const char* Order_Names[] =
	{
		"TIME",
		"EXECUTION",
	};
	
	static SortOrder Order = Order_Time;
	
	BeginLine();
	Text("Order = ");
	Order = (SortOrder)ComboBox("Order", Order_Names, Order_Max, Order);
	EndLine();
	
	switch (Order)
	{
	case Order_Time:
	{
		std::sort(counters->begin(), counters->end(),
		[](const PerformanceCounter& A, const PerformanceCounter& B)->bool
		{
			bool result = A.GetDelta() > B.GetDelta();
			return result;
		});
	} break;
	case Order_Execution:
	{
		std::sort(counters->begin(), counters->end(),
		[](const PerformanceCounter& A, const PerformanceCounter& B)->bool
		{
			bool result = A.SequenceNumber < B.SequenceNumber;
			return result;
		});
	} break;
	}
}

static void RenderPerfomanceCounters(Interface::UserInterface *UI,
	const sf::RenderTarget *Target, PerformanceSample* sample)
{
	const float FrameTime = sample->Time; // (context->FrameEndTime - context->FrameBeginTime);
	Interface::AutoLayoutCursor* const Cursor = UI->GetLayoutCursor();

	const char* Compiler = "(Unknown Compiler)";
#if _MSC_VER
#if _DEBUG
	Compiler = "MSVC x64 _DEBUG";
#else
	Compiler = "MSVC x64 _RELEASE";
#endif

#endif

	auto& counters = sample->Counters;
	static bool Expand = true;

	{
		Sort(&counters);

		BeginLine();

		sf::FloatRect BB = sf::FloatRect(
			Cursor->Position,
			sf::Vector2f(600.0f, Cursor->LineHeight));
		Cursor->Advance(BB.width, BB.height);
		UI->Image(BB, 0, sf::Color(200, 200, 200));

		float X = 0.0f;
		for (int32_t index = 0; index < counters.size(); index++)
		{
			PerformanceCounter* counter = counters.data() + index;
			float width = (BB.width * (counter->GetDelta() / FrameTime));
			UI->Image(sf::FloatRect(
				BB.left + X, BB.top, width, BB.height),
				0, counter->Color);
			if (width >= 50.0f)
			{
				UI->TextColor(sf::FloatRect(X + 5.0f, BB.top, 0.0f, 0.0f),
					counter->Name, sf::Color::Black);
			}
			X += width;
		}

		CheckBox("+ Expand", &Expand);

		EndLine();
	}

	if (Expand)
	{
		for (int32_t index = 0; index < counters.size(); index++)
		{
			PerformanceCounter* counter = counters.data() + index;

			BeginLine();
			Cursor->Position.x = 15.0f; // set padding

			// @TODO Auto::Image()
			{
				float width = Cursor->LineHeight;
				UI->Image(sf::FloatRect(
					Cursor->Position,
					sf::Vector2f(width, width)),
					0, counter->Color);
				Cursor->Advance(width, width);
			}


			sf::Time time = sf::seconds(counter->GetDelta());

			Text("%05ius (%02ims) (%03i%%) %s",
				(int32_t)time.asMicroseconds(),
				(int32_t)time.asMilliseconds(),
				(int32_t)ceilf((counter->GetDelta() / FrameTime) * 100.0f),
				counter->Name);


			EndLine();
		}
	}
}

static void RenderVLine(sf::RenderTexture* texture, int32_t min, int32_t max,
	int32_t x, sf::Color color)
{
	sf::RectangleShape rectangle;
	rectangle.setFillColor(color);
	rectangle.setPosition(sf::Vector2f((float)x, (float)min));
	rectangle.setSize(sf::Vector2f((float)1, (float)(max - min)));
	texture->draw(rectangle);
}

static int32_t GetMiliseconds(float seconds)
{
	int32_t result = (int32_t)sf::seconds(seconds).asMilliseconds();
	return result;
}

static void UpdateRow(sf::RenderTexture* texture, int32_t x, float value)
{
	const int32_t height = (int32_t)texture->getSize().y;
	RenderVLine(texture, 0, height, x, sf::Color::Black);
	RenderVLine(texture, 0, height, x, sf::Color(255, 255, 255, 150));

	RenderVLine(texture, 0, GetMiliseconds(value), x, GetColor(x));
}

static PerformanceSample* GetSample(DebugContext* context, int32_t index)
{
	assert(context->Samples.size());
	PerformanceSample* result = &context->Samples[
		std::clamp(index, 0, (int32_t)context->Samples.size() - 1)];
	return result;
}

static PerformanceSample *WriteSample(DebugContext* context, int32_t index)
{
	PerformanceSample* result = GetSample(context, context->CurrentSample);
	result->Time = context->FrameEndTime - context->FrameBeginTime;
	result->Counters = context->Counters; // copy
	result->Frame = context->FrameCounter;

	UpdateRow(&context->GraphTexture, context->CurrentSample, result->Time * (float)context->Zoom);
	return result;
}

static void RenderDebugUI(void)
{
	DEFINE_LOCAL_CONTEXT;

	if (Begin("Variables"))
	{
		for (auto& It : context->Variables)
		{
			CheckBox(It.first.c_str(), &It.second.Value);
		}
		End();
	}

	if (Begin("Performance", 1000.0f))
	{
		if (context->GatherSamples)
		{
			context->CurrentSample++;
			if (context->CurrentSample >= context->Samples.size())
			{
				context->CurrentSample = 0;
			}
		}

		if (context->GatherSamples)
		{
			WriteSample(context, context->CurrentSample);
		}

		//

		Interface::UserInterface* UI = context->UI;
		Interface::AutoLayoutCursor* Cursor = UI->GetLayoutCursor();

		Cursor->Position.y -= 18.0f;

		//
		BeginLine();

		if (Button("Clear Sample Buffer"))
		{
			int32_t size = context->Samples.size();
			context->Samples.clear();
			context->Samples.resize(size);

			context->GraphTexture.clear(sf::Color::White);
		}

		CheckBox("Write Samples", &context->GatherSamples);

		static int32_t SampleBufferSize = 256;
		I32(&SampleBufferSize, "Buffer Size");
		if (context->Samples.size() != SampleBufferSize)
		{

		}

		I32(&context->Zoom, "Zoom");

		EndLine();
		//
		RenderPerfomanceCounters(UI, context->Target, GetSample(context,
			context->InspectedSample >= 0 ? context->InspectedSample :
			context->CurrentSample));
		
		// Inspector
		{
			sf::FloatRect BB(
				5.0f, Cursor->Position.y,
				UI->GetWindowSize().x - 25.0f, 250.0f);
			BB.height = std::max(BB.height,
				(UI->GetWindowSize().y - BB.top - 25.0f));

			UI->Image(BB, &Context->GraphTexture.getTexture());

			const int32_t SampleCount = context->Samples.size();
			const float row_width = BB.width / (float)SampleCount;

			UI->Image(sf::FloatRect(
				BB.left + ((float)context->CurrentSample * row_width),
				BB.top, row_width, BB.height), 0, GetColor(context->CurrentSample));

			//
			if (context->InspectedSample >= 0)
			{
				UI->Image(sf::FloatRect(
					BB.left + ((float)context->InspectedSample * row_width),
					BB.top, row_width, BB.height), 0,
					Blink(sf::Color::Blue, sf::Color(255, 0, 0, 255), fmodf(context->Clock.getElapsedTime().asSeconds(), 3.0f)));
			}

			if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
			{
				sf::Vector2f position = UI->GetCursorPositionRelativeToWindow();
				if (BB.contains(position))
				{
					position.x -= BB.left;
					context->InspectedSample = std::clamp((int32_t)floorf(position.x / row_width),
						0, SampleCount - 1);
				}
				else
				{
					context->InspectedSample = -1;
				}
			}

			if (sf::Mouse::isButtonPressed(sf::Mouse::Right))
			{
				context->InspectedSample = -1;
			}
			//

			Cursor->Advance(BB.width, BB.height);

			//
		}

		End();
	}
}

void Debug::EndFrame()
{
	DEFINE_LOCAL_CONTEXT;
	context->FrameEndTime = GetElapsedTime();
	context->OutputStream.clear();
	context->RenderCommands.Flush();

	RenderDebugUI();
	
	context->Counters.clear();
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

int32_t Debug::Begin(const char *name, float width)
{
	using namespace Interface::WindowStyle;
	DEFINE_LOCAL_CONTEXT;
	int32_t result = context->UI->BeginWindow(name, sf::FloatRect(325.0f, 55.0f, width, 280.0f),
		Modal | TitleBarButtons | Resizable | DebugFlag | HideOnCreation | Scrollable);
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

void Debug::BeginPerformanceCounter(const char* name)
{
	DEFINE_LOCAL_CONTEXT;
	PerformanceCounter* counter = &context->Counters.emplace_back();
	counter->Name = name;
	counter->BeginTime = GetElapsedTime();
	counter->SequenceNumber = (context->Counters.size() - 1);
	counter->Color = GetColor(counter->SequenceNumber);
	assert(!context->InPerfCounterBlock);
	context->InPerfCounterBlock = true;
	
}

void Debug::EndPerformanceCounter()
{
	DEFINE_LOCAL_CONTEXT;
	PerformanceCounter* counter = &context->Counters.back();
	counter->EndTime = GetElapsedTime();
	
	assert(context->InPerfCounterBlock);
	context->InPerfCounterBlock = false;
}