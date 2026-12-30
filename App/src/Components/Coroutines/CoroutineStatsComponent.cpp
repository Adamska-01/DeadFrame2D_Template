#include "Components/Coroutines/CoroutineStatsComponent.h"
#include "Utilities/Text/TextFormat.h"
#include <Core/Context/Systems/Coroutines/CoroutineScheduler.h>
#include <Core/Services/Time/Abstractions/ITimeProvider.h>
#include <Utilities/Debugging/Guards.h>
#include <string>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Utilities;


CoroutineStatsComponent::CoroutineStatsComponent(
	const ComponentHandle<Text>& tasksText,
	const ComponentHandle<Text>& timeScaleText)
	: tasksText(tasksText),
	timeScaleText(timeScaleText)
{
}


void CoroutineStatsComponent::Init()
{
	scheduler = Guard::AgainstNullAssignment(GetGameObject()->CoreContext().coroutineScheduler, NAME_OF(scheduler));
	frameTimer = Guard::AgainstNullAssignment(GetGameObject()->ServiceContext().frameTimer, NAME_OF(frameTimer));
}


void CoroutineStatsComponent::Update(float deltaTime)
{
	if (tasksText == nullptr || timeScaleText == nullptr)
		return;

	tasksText->SetText(std::to_string(scheduler->GetActiveTaskCount()));
	timeScaleText->SetText(TextFormat::Decimal(frameTimer->GetTimeScale(), 2) + "x");
}