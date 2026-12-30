#include "Components/Coroutines/CoroutineDemoComponent.h"
#include <algorithm>
#include <Core/Context/Systems/Coroutines/CoroutineScheduler.h>
#include <Core/Services/Time/Abstractions/ITimeProvider.h>
#include <Utilities/Debugging/Guards.h>
#include <Utilities/Helpers/Coroutines/CoroutineHelpers.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Utilities;


namespace
{
	constexpr int SEQUENCE_STOPS = 4;

	constexpr float SEQUENCE_PAUSE_SECONDS = 0.8f;

	constexpr float EVERY_FRAME_SECONDS = 3.0f;

	constexpr int TICK_COUNT = 5;

	constexpr float TICK_SECONDS = 1.0f;

	constexpr float CANCEL_JOB_SECONDS = 5.0f;

	/** @brief Time each runner of the hand-off needs for its half of the track. */
	constexpr float HAND_OFF_LEG_SECONDS = 1.5f;

	/** @brief Where the runners meet, as a share of the track. */
	constexpr float HAND_OFF_POINT = 0.5f;


	std::string Percent(float progress)
	{
		return std::to_string(static_cast<int>(std::clamp(progress, 0.0f, 1.0f) * 100.0f)) + "%";
	}
}


CoroutineDemoComponent::CoroutineDemoComponent(const std::array<DemoLane, CoroutineStage::LANE_COUNT>& lanes)
	: lanes(lanes)
{
}


void CoroutineDemoComponent::Init()
{
	scheduler = Guard::AgainstNullAssignment(GetGameObject()->CoreContext().coroutineScheduler, NAME_OF(scheduler));
	frameTimer = Guard::AgainstNullAssignment(GetGameObject()->ServiceContext().frameTimer, NAME_OF(frameTimer));
}


DemoLane& CoroutineDemoComponent::GetLane(DemoLaneId id)
{
	return lanes[static_cast<size_t>(id)];
}

void CoroutineDemoComponent::Begin(DemoLaneId id)
{
	auto& lane = GetLane(id);
	lane.isRunning = true;

	for (const auto& marker : { lane.marker, lane.partnerMarker })
	{
		if (marker == nullptr)
			continue;

		marker->SetClass("running", true);
		marker->SetClass("done", false);
		marker->SetClass("cancelled", false);
	}

	MoveMarker(lane.marker, id, 0.0f);
	MoveMarker(lane.partnerMarker, id, HAND_OFF_POINT);
	SetStatus(id, "Running");
}

void CoroutineDemoComponent::Finish(DemoLaneId id, const std::string& status, const std::string& outcome)
{
	auto& lane = GetLane(id);
	lane.isRunning = false;

	for (const auto& marker : { lane.marker, lane.partnerMarker })
	{
		if (marker == nullptr)
			continue;

		marker->SetClass("running", false);
		marker->SetClass(outcome, true);
	}

	SetStatus(id, status);
}

void CoroutineDemoComponent::SetStatus(DemoLaneId id, const std::string& status)
{
	auto& lane = GetLane(id);

	if (lane.status == nullptr)
		return;

	lane.status->SetText(status);
}

void CoroutineDemoComponent::MoveMarker(const ComponentHandle<RectTransform>& marker, DemoLaneId id, float progress)
{
	if (marker == nullptr)
		return;

	const auto& lane = GetLane(id);

	marker->SetAnchoredPosition(lane.start + (lane.end - lane.start) * std::clamp(progress, 0.0f, 1.0f));
}


Task CoroutineDemoComponent::RunSequence()
{
	for (auto stop = 0; stop < SEQUENCE_STOPS; ++stop)
	{
		MoveMarker(GetLane(DemoLaneId::SEQUENCE).marker, DemoLaneId::SEQUENCE,
			static_cast<float>(stop) / static_cast<float>(SEQUENCE_STOPS - 1));
		SetStatus(DemoLaneId::SEQUENCE, "Step " + std::to_string(stop + 1) + " of " + std::to_string(SEQUENCE_STOPS));

		co_await CoroutineHelpers::WaitSeconds(SEQUENCE_PAUSE_SECONDS);
	}

	Finish(DemoLaneId::SEQUENCE, "Done", "done");
}

Task CoroutineDemoComponent::RunEveryFrame()
{
	auto elapsed = 0.0f;
	auto frames = 0;

	while (elapsed < EVERY_FRAME_SECONDS)
	{
		elapsed += frameTimer->DeltaTime();
		++frames;

		MoveMarker(GetLane(DemoLaneId::EVERY_FRAME).marker, DemoLaneId::EVERY_FRAME, elapsed / EVERY_FRAME_SECONDS);
		SetStatus(DemoLaneId::EVERY_FRAME, std::to_string(frames) + " frames");

		co_await CoroutineHelpers::WaitFrame();
	}

	Finish(DemoLaneId::EVERY_FRAME, "Done after " + std::to_string(frames) + " frames", "done");
}

Task CoroutineDemoComponent::RunTicks(DemoLaneId id, bool isUnscaled)
{
	for (auto tick = 1; tick <= TICK_COUNT; ++tick)
	{
		// The only difference between the two lanes is which wait they use
		if (isUnscaled)
		{
			co_await CoroutineHelpers::WaitSecondsUnscaled(TICK_SECONDS);
		}
		else
		{
			co_await CoroutineHelpers::WaitSeconds(TICK_SECONDS);
		}

		MoveMarker(GetLane(id).marker, id, static_cast<float>(tick) / static_cast<float>(TICK_COUNT));
		SetStatus(id, "Tick " + std::to_string(tick) + " of " + std::to_string(TICK_COUNT));
	}

	Finish(id, "Done", "done");
}

Task CoroutineDemoComponent::RunCancelJob()
{
	cancelJobProgress = 0.0f;

	while (cancelJobProgress < 1.0f)
	{
		cancelJobProgress += frameTimer->DeltaTime() / CANCEL_JOB_SECONDS;

		MoveMarker(GetLane(DemoLaneId::CANCEL).marker, DemoLaneId::CANCEL, cancelJobProgress);
		SetStatus(DemoLaneId::CANCEL, "Working " + Percent(cancelJobProgress));

		co_await CoroutineHelpers::WaitFrame();
	}

	// The scheduler deletes this task as soon as it ends, so let go of it first
	cancelJob = nullptr;

	Finish(DemoLaneId::CANCEL, "Finished", "done");
}

Task CoroutineDemoComponent::RunFirstRunner()
{
	auto elapsed = 0.0f;

	while (elapsed < HAND_OFF_LEG_SECONDS)
	{
		elapsed += frameTimer->DeltaTime();

		MoveMarker(GetLane(DemoLaneId::HAND_OFF).marker, DemoLaneId::HAND_OFF,
			HAND_OFF_POINT * elapsed / HAND_OFF_LEG_SECONDS);

		co_await CoroutineHelpers::WaitFrame();
	}

	isFirstRunnerDone = true;

	SetStatus(DemoLaneId::HAND_OFF, "Task 1 done");
}

Task CoroutineDemoComponent::RunSecondRunner()
{
	SetStatus(DemoLaneId::HAND_OFF, "Waiting for task 1");

	// Another coroutine is what it waits for, so it checks once a frame
	while (!isFirstRunnerDone)
	{
		co_await CoroutineHelpers::WaitFrame();
	}

	auto elapsed = 0.0f;

	while (elapsed < HAND_OFF_LEG_SECONDS)
	{
		elapsed += frameTimer->DeltaTime();

		MoveMarker(GetLane(DemoLaneId::HAND_OFF).partnerMarker, DemoLaneId::HAND_OFF,
			HAND_OFF_POINT + (1.0f - HAND_OFF_POINT) * elapsed / HAND_OFF_LEG_SECONDS);

		co_await CoroutineHelpers::WaitFrame();
	}

	Finish(DemoLaneId::HAND_OFF, "Done", "done");
}


void CoroutineDemoComponent::Start(DemoLaneId id)
{
	if (GetLane(id).isRunning)
		return;

	Begin(id);

	switch (id)
	{
	case DemoLaneId::SEQUENCE:
		scheduler->StartCoroutine(RunSequence());
		break;

	case DemoLaneId::EVERY_FRAME:
		scheduler->StartCoroutine(RunEveryFrame());
		break;

	case DemoLaneId::SCALED_TIME:
		scheduler->StartCoroutine(RunTicks(id, false));
		break;

	case DemoLaneId::UNSCALED_TIME:
		scheduler->StartCoroutine(RunTicks(id, true));
		break;

	case DemoLaneId::CANCEL:
		cancelJob = &scheduler->StartCoroutine(RunCancelJob());
		break;

	case DemoLaneId::HAND_OFF:
		isFirstRunnerDone = false;

		scheduler->StartCoroutine(RunFirstRunner());
		scheduler->StartCoroutine(RunSecondRunner());
		break;
	}
}

void CoroutineDemoComponent::StartAll()
{
	for (size_t i = 0; i < lanes.size(); ++i)
	{
		Start(static_cast<DemoLaneId>(i));
	}
}

void CoroutineDemoComponent::CancelJob()
{
	if (cancelJob == nullptr)
		return;

	cancelJob->Cancel();

	// The scheduler deletes the task on its next update
	cancelJob = nullptr;

	Finish(DemoLaneId::CANCEL, "Cancelled at " + Percent(cancelJobProgress), "cancelled");
}