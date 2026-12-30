#include "Builders/UI/ControlsSectionBuilder.h"
#include "Builders/UI/DropdownSectionBuilder.h"
#include "Builders/UI/InputSectionBuilder.h"
#include "Builders/UI/LayoutSectionBuilder.h"
#include "Builders/UI/ScrollSectionBuilder.h"
#include "Constants/Paths/AppPaths.h"
#include "Constants/UI/Palette.h"
#include "Constants/UI/UIShowcaseLayout.h"
#include "Scenes/ExampleScene.h"
#include "Scenes/UIShowcaseScene.h"
#include "Utilities/Scene/SceneSetup.h"
#include "Utilities/UI/UIFactory.h"
#include <algorithm>
#include <Engine/ECS/Component/UI/Layout/VerticalLayoutGroup.h>
#include <Engine/ECS/Component/UI/ScrollView.h>
#include <Engine/ECS/System/Scene/SceneManager.h>


using namespace DF2D::Core;
using namespace DF2D::Engine;
using namespace DF2D::Data;
using namespace Constants::Palette;
using namespace Constants::UIShowcaseLayout;


namespace
{
	constexpr float TITLE_HEIGHT = 44.0f;

	constexpr float SUBTITLE_HEIGHT = 22.0f;

	constexpr float BACK_BUTTON_WIDTH = 200.0f;

	constexpr float BACK_BUTTON_HEIGHT = 52.0f;


	void CreateHeader(const ObjectHandle<GameObject>& canvasObject, float width)
	{
		auto title = UIFactory::CreateLabel(canvasObject, "UI system", { PAGE_MARGIN, PAGE_MARGIN },
			{ width, TITLE_HEIGHT }, 40.0f, TEXT_COLOR, TextAlignment::LEFT);
		title->GetGameObject()->GetComponent<RectTransform>()->AddClass("title");

		UIFactory::CreateLabel(canvasObject, "Scroll the page. Every section has controls that change what it shows.",
			{ PAGE_MARGIN, PAGE_MARGIN + TITLE_HEIGHT }, { width, SUBTITLE_HEIGHT }, 15.0f, MUTED_COLOR, TextAlignment::LEFT);
	}

	ComponentHandle<Button> CreateBackButton(const ObjectHandle<GameObject>& canvasObject)
	{
		auto backButton = UIFactory::CreateButton(canvasObject, "Back", { -PAGE_MARGIN, PAGE_MARGIN },
			{ BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT }, UIAnchor::TOP_RIGHT)->GetButton();
		backButton->OnClick.AddHandle(backButton, []() { SceneManager::LoadScene<ExampleScene>(); });

		return backButton;
	}

	/** @brief Every section in one scrolling column. */
	ObjectHandle<GameObject> CreatePage(const ObjectHandle<GameObject>& canvasObject, const Vector2F& canvasSize)
	{
		auto top = PAGE_MARGIN + HEADER_HEIGHT;

		auto page = UIFactory::CreateElement(canvasObject, { PAGE_MARGIN, top },
			{ canvasSize.x - PAGE_MARGIN * 2.0f, canvasSize.y - top - PAGE_MARGIN });

		auto scroll = page->AddComponent<ScrollView>();
		scroll->SetHorizontal(true);

		page->AddComponent<VerticalLayoutGroup>()->SetSpacing(SECTION_GAP);

		return page;
	}
}


void UIShowcaseScene::Enter()
{
	SceneSetup::CreateCamera();

	auto canvas = SceneSetup::CreateCanvas(Constants::Paths::Files::UI_SHOWCASE_STYLESHEET);
	auto canvasObject = canvas->GetGameObject();
	auto canvasSize = SceneSetup::GetTargetSize() * (1.0f / SceneSetup::GetCanvasScale(canvas));

	auto page = CreatePage(canvasObject, canvasSize);
	auto sectionWidth = std::max(MIN_SECTION_WIDTH, canvasSize.x - PAGE_MARGIN * 2.0f - SCROLLBAR_GUTTER);

	LayoutSectionBuilder::Build(page, sectionWidth);
	ScrollSectionBuilder::Build(page, sectionWidth);
	InputSectionBuilder::Build(page, sectionWidth);
	DropdownSectionBuilder::Build(page, sectionWidth);
	ControlsSectionBuilder::Build(page, sectionWidth);

	CreateHeader(canvasObject, canvasSize.x - PAGE_MARGIN * 2.0f - BACK_BUTTON_WIDTH);

	SceneSetup::AddMenuNavigation(canvasObject, CreateBackButton(canvasObject));
}