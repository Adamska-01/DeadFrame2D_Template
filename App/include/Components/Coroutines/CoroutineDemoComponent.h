#pragma once
#include "Data/Coroutines/CoroutineStage.h"
#include "Data/Coroutines/DemoLaneId.h"
#include <array>
#include <Core/Context/Systems/Coroutines/Task.h>
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>
#include <string>


/**
 * @brief Runs the coroutines behind each lane of the stage.
 *
 * Every demonstration is a member function returning a Task.
 */
class CoroutineDemoComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(CoroutineDemoComponent, DF2D::Engine::GameComponent);


private:
	DF2D::Core::CoroutineScheduler* scheduler = nullptr;

	DF2D::Core::ITimeProvider* frameTimer = nullptr;

	std::array<DemoLane, CoroutineStage::LANE_COUNT> lanes;

	/**
	 * @brief The running Cancel job, or null.
	 *
	 * The scheduler deletes a task the moment it ends, so this is cleared by the job itself and
	 * by Cancel. Never touch it after that.
	 */
	DF2D::Core::Task* cancelJob = nullptr;

	float cancelJobProgress = 0.0f;

	/** @brief Set by the first runner of the hand-off when it finishes; the second one waits for it. */
	bool isFirstRunnerDone = false;


	DemoLane& GetLane(DemoLaneId id);

	void Begin(DemoLaneId id);

	void Finish(DemoLaneId id, const std::string& status, const std::string& outcome);

	void SetStatus(DemoLaneId id, const std::string& status);

	void MoveMarker(const DF2D::Engine::ComponentHandle<DF2D::Engine::RectTransform>& marker, DemoLaneId id, float progress);


	// Coroutines
	DF2D::Core::Task RunSequence();

	DF2D::Core::Task RunEveryFrame();

	DF2D::Core::Task RunTicks(DemoLaneId id, bool isUnscaled);

	DF2D::Core::Task RunCancelJob();

	DF2D::Core::Task RunFirstRunner();

	DF2D::Core::Task RunSecondRunner();


public:
	CoroutineDemoComponent(const std::array<DemoLane, CoroutineStage::LANE_COUNT>& lanes);


	virtual void Init() override;


	/** @brief Does nothing while the lane is already running. */
	void Start(DemoLaneId id);

	/** @brief Starts every lane in the same frame. */
	void StartAll();

	/** @brief Ends the Cancel lane's job where it stands. */
	void CancelJob();
};