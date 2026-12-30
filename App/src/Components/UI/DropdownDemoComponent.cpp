#include "Components/UI/DropdownDemoComponent.h"
#include <string>
#include <vector>


using namespace DF2D::Engine;


namespace
{
	const std::vector<std::string> STARTING_OPTIONS = { "Apple", "Banana", "Cherry", "Dragon fruit" };
}


DropdownDemoComponent::DropdownDemoComponent(
	const ComponentHandle<Dropdown>& dropdown,
	const ComponentHandle<Text>& selectedText,
	const ComponentHandle<Text>& countText)
	: dropdown(dropdown),
	selectedText(selectedText),
	countText(countText)
{
}


void DropdownDemoComponent::Refresh()
{
	if (dropdown == nullptr || selectedText == nullptr || countText == nullptr)
		return;

	auto index = dropdown->GetSelectedIndex();

	selectedText->SetText(index < 0
		? "Selected: nothing"
		: "Selected: " + dropdown->GetSelectedOption() + " (index " + std::to_string(index) + ")");

	countText->SetText("Options: " + std::to_string(dropdown->GetOptions().size()));
}

void DropdownDemoComponent::AddOption()
{
	if (dropdown == nullptr)
		return;

	dropdown->AddOption("Option " + std::to_string(nextNumber));

	++nextNumber;

	Refresh();
}

void DropdownDemoComponent::ResetOptions()
{
	if (dropdown == nullptr)
		return;

	dropdown->SetOptions(STARTING_OPTIONS);

	Refresh();
}

void DropdownDemoComponent::ClearOptions()
{
	if (dropdown == nullptr)
		return;

	dropdown->ClearOptions();

	Refresh();
}