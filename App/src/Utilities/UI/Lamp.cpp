#include "Utilities/UI/Lamp.h"


void Lamp::Set(bool on)
{
	if (on == isOn || box == nullptr)
		return;

	isOn = on;

	box->SetClass("on", on);
}