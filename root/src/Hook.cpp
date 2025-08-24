#include  "include/Hook.h"
#include <external/MinHook/include/MinHook.h>

Hook::Hook(void* target, void* detour) :
	_target(target), _detour(detour)
{
	Install();
}

Hook::~Hook()
{
	Remove();
}

bool Hook::Install()
{
	if (_trampoline != nullptr) return true;

	if (MH_CreateHook(_target, _detour, &_trampoline) == MH_OK)
	{
		return MH_EnableHook(_target) == MH_OK;
	}

	return false;
}

bool Hook::Remove()
{
	if (_trampoline == nullptr) return true;

	if (MH_DisableHook(_target) == MH_OK)
	{
		if (MH_RemoveHook(_target) == MH_OK)
		{
			_trampoline = nullptr;
			return true;
		}
	}
	return false;
}