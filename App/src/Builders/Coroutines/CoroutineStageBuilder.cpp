#include "Builders/Coroutines/CoroutineStageBuilder.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/SidebarLayout.h"
#include "Utilities/UI/UIFactory.h"
#include <array>
#include <functional>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::SidebarLayout;


namespace
{
	/** @brief The name of a lane and the call it demonstrates. */
	struct LaneCaption
	{
		std::string title;

		std::string call;

		/** @brief Extra explanation under the call. Empty for most lanes. */
		std::string note;
	};

	const std::array<LaneCaption, CoroutineStage::LANE_COUNT> CAPTIONS
	{
		LaneCaption{ "Sequence", "WaitSeconds(0.8)", "" },
		LaneCaption{ "Every frame", "WaitFrame()", "" },
		LaneCaption{ "Scaled time", "WaitSeconds(1)", "" },
		LaneCaption{ "Unscaled time", "WaitSecondsUnscaled(1)", "" },
		LaneCaption{ "Cancel", "Task::Cancel()", "" },
		LaneCaption{ "Hand-off", "task 2 waits for task 1", "Round = task 1, square = task 2. Task 2 checks a shared flag every frame." }
	};

	constexpr float PANEL_PADDING = 32.0f;

	constexpr float HEADER_HEIGHT = 96.0f;

	constexpr float CAPTION_WIDTH = 210.0f;

	constexpr float BUTTON_WIDTH = 100.0f;

	constexpr float BUTTON_HEIGHT = 44.0f;

	constexpr float BUTTON_GAP = 8.0f;

	/** @brief Room for the Run and Cancel buttons side by side. */
	constexpr float BUTTONS_WIDTH = BUTTON_WIDTH * 2.0f + BUTTON_GAP;

	constexpr float COLUMN_GAP = 24.0f;

	constexpr float STATUS_WIDTH = 220.0f;

	constexpr float TRACK_LEFT = PANEL_PADDING + CAPTION_WIDTH + BUTTONS_WIDTH + COLUMN_GAP;

	constexpr float TRACK_THICKNESS = 4.0f;

	constexpr float MARKER_SIZE = 28.0f;

	constexpr float TITLE_HEIGHT = 26.0f;

	constexpr float CALL_HEIGHT = 20.0f;

	constexpr float NOTE_HEIGHT = 54.0f;


	float LaneHeight(const Vector2F& panelSize)
	{
		return (panelSize.y - HEADER_HEIGHT - PANEL_PADDING) / static_cast<float>(CoroutineStage::LANE_COUNT);
	}

	/** @brief The lane's vertical middle, from the top of the panel. */
	float LaneCenterY(const Vector2F& panelSize, size_t index)
	{
		return HEADER_HEIGHT + LaneHeight(panelSize) * (static_cast<float>(index) + 0.5f);
	}

	void CreateHeader(const ObjectHandle<GameObject>& panel, const Vector2F& panelSize)
	{
		auto width = panelSize.x - PANEL_PADDING * 2.0f;

		UIFactory::CreateLabel(panel, "Six coroutines, one scheduler", { PANEL_PADDING, PANEL_PADDING },
			{ width, 30.0f }, 24.0f, TEXT_COLOR, TextAlignment::LEFT);
		UIFactory::CreateLabel(panel, "Each lane is a Task. The scheduler resumes it when its wait is over.",
			{ PANEL_PADDING, PANEL_PADDING + 36.0f }, { width, 20.0f }, 15.0f, MUTED_COLOR, TextAlignment::LEFT);
	}

	ComponentHandle<RectTransform> CreateMarker(
		const ObjectHandle<GameObject>& panel,
		const Vector2F& position,
		const std::string& extraClass)
	{
		auto marker = UIFactory::CreateBox(panel, position, { MARKER_SIZE, MARKER_SIZE }, "coroutine-marker");

		if (!extraClass.empty())
		{
			marker->AddClass(extraClass);
		}

		return marker;
	}

	DemoLane CreateLane(const ObjectHandle<GameObject>& panel, const Vector2F& panelSize, size_t index)
	{
		auto centerY = LaneCenterY(panelSize, index);
		auto trackRight = panelSize.x - PANEL_PADDING - STATUS_WIDTH - COLUMN_GAP;

		UIFactory::CreateLabel(panel, CAPTIONS[index].title,
			{ PANEL_PADDING, centerY - TITLE_HEIGHT }, { CAPTION_WIDTH, TITLE_HEIGHT },
			22.0f, TEXT_COLOR, TextAlignment::LEFT);
		UIFactory::CreateLabel(panel, CAPTIONS[index].call,
			{ PANEL_PADDING, centerY + 2.0f }, { CAPTION_WIDTH, CALL_HEIGHT },
			14.0f, MUTED_COLOR, TextAlignment::LEFT);

		if (!CAPTIONS[index].note.empty())
		{
			UIFactory::CreateLabel(panel, CAPTIONS[index].note,
				{ PANEL_PADDING, centerY + 2.0f + CALL_HEIGHT + 4.0f }, { CAPTION_WIDTH, NOTE_HEIGHT },
				13.0f, MUTED_COLOR, TextAlignment::LEFT);
		}

		UIFactory::CreateBox(panel, { TRACK_LEFT, centerY - TRACK_THICKNESS * 0.5f },
			{ trackRight - TRACK_LEFT, TRACK_THICKNESS }, "coroutine-track");

		DemoLane lane;
		lane.start = { TRACK_LEFT, centerY - MARKER_SIZE * 0.5f };
		lane.end = { trackRight - MARKER_SIZE, centerY - MARKER_SIZE * 0.5f };
		lane.marker = CreateMarker(panel, lane.start, "");

		if (index == static_cast<size_t>(DemoLaneId::HAND_OFF))
		{
			lane.partnerMarker = CreateMarker(panel, lane.start, "partner");
		}

		lane.status = UIFactory::CreateLabel(panel, "Ready",
			{ panelSize.x - PANEL_PADDING - STATUS_WIDTH, centerY - CALL_HEIGHT * 0.5f }, { STATUS_WIDTH, CALL_HEIGHT },
			15.0f, ACCENT_COLOR, TextAlignment::RIGHT);

		return lane;
	}

	void CreateButton(
		const ObjectHandle<GameObject>& panel,
		const std::string& text,
		const Vector2F& position,
		const std::function<void()>& onClick)
	{
		auto button = UIFactory::CreateButton(panel, text, position, { BUTTON_WIDTH, BUTTON_HEIGHT })->GetButton();
		button->AddClass("secondary");
		button->OnClick.AddHandle(button, onClick);
	}
}


namespace CoroutineStageBuilder
{
	CoroutineStage CreateStage(const ObjectHandle<GameObject>& canvasObject, const Vector2F& canvasSize)
	{
		auto panelSize = Vector2F(
			canvasSize.x - SIDEBAR_WIDTH - SCREEN_MARGIN * 3.0f,
			canvasSize.y - SCREEN_MARGIN * 2.0f);

		auto panelRect = UIFactory::CreateBox(canvasObject, { SCREEN_MARGIN, SCREEN_MARGIN }, panelSize, "card");
		panelRect->AddClass("coroutine-stage");

		CoroutineStage stage;
		stage.panel = panelRect->GetGameObject();
		stage.size = panelSize;

		CreateHeader(stage.panel, panelSize);

		for (size_t i = 0; i < stage.lanes.size(); ++i)
		{
			stage.lanes[i] = CreateLane(stage.panel, panelSize, i);
		}

		return stage;
	}

	void CreateButtons(const CoroutineStage& stage, const ComponentHandle<CoroutineDemoComponent>& demo)
	{
		for (size_t i = 0; i < stage.lanes.size(); ++i)
		{
			auto id = static_cast<DemoLaneId>(i);
			auto top = LaneCenterY(stage.size, i) - BUTTON_HEIGHT * 0.5f;
			auto left = PANEL_PADDING + CAPTION_WIDTH;

			CreateButton(stage.panel, "Run", { left, top }, [demo, id]() { demo->Start(id); });

			if (id == DemoLaneId::CANCEL)
			{
				CreateButton(stage.panel, "Cancel", { left + BUTTON_WIDTH + BUTTON_GAP, top },
					[demo]() { demo->CancelJob(); });
			}
		}
	}
}