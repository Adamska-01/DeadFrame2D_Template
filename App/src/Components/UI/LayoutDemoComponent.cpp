#include "Components/UI/LayoutDemoComponent.h"
#include <array>
#include <Data/Systems/UI/UIStyleProperty.h>


using namespace DF2D::Engine;
using namespace DF2D::Data;


namespace
{
	/** @brief CSS values, in the order of the dropdown's options. */
	const std::array<const char*, 4> ALIGNMENTS = { "flex-start", "center", "flex-end", "space-between" };
}


LayoutDemoComponent::LayoutDemoComponent(const LayoutDemoParts& parts)
	: parts(parts)
{
}


void LayoutDemoComponent::SetSpacing(float value)
{
	for (const auto& group : parts.groups)
	{
		if (group == nullptr)
			continue;

		group->SetSpacing(value);
	}
}

void LayoutDemoComponent::SetPadding(float value)
{
	for (const auto& group : parts.groups)
	{
		if (group == nullptr)
			continue;

		group->SetPadding(LayoutPadding{ .left = value, .right = value, .top = value, .bottom = value });
	}
}

void LayoutDemoComponent::SetAlignment(int index)
{
	if (index < 0 || index >= static_cast<int>(ALIGNMENTS.size()))
		return;

	for (const auto& group : parts.alignedGroups)
	{
		if (group == nullptr)
			continue;

		group->SetStyleProperty(UIStyleProperty::JUSTIFY_CONTENT, ALIGNMENTS[static_cast<size_t>(index)]);
	}
}

void LayoutDemoComponent::SetGridFlow(int index)
{
	if (parts.grid == nullptr)
		return;

	parts.grid->SetFlow(index == 0 ? GridFlow::ROWS : GridFlow::COLUMNS);
}

void LayoutDemoComponent::SetTileGrows(bool grows)
{
	if (parts.growingTile == nullptr)
		return;

	parts.growingTile->SetFlexGrow(grows ? 1.0f : 0.0f);
}