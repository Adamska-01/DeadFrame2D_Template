#pragma once
#include "Data/UI/LayoutDemoParts.h"
#include <Engine/ECS/Entity/Component/Core/GameComponent.h>


/**
 * @brief Applies the section's controls to its layout groups.
 */
class LayoutDemoComponent : public DF2D::Engine::GameComponent
{
	TYPE_INFO(LayoutDemoComponent, DF2D::Engine::GameComponent);


private:
	LayoutDemoParts parts;


public:
	explicit LayoutDemoComponent(const LayoutDemoParts& parts);


	void SetSpacing(float value);

	/** @brief The same on all sides. */
	void SetPadding(float value);

	/** @brief Start, centre, end or space-between. */
	void SetAlignment(int index);

	/** @brief Fill rows first or columns first. */
	void SetGridFlow(int index);

	void SetTileGrows(bool grows);
};