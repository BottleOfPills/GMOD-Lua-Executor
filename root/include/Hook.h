#pragma once

#include "Logger.h"

class Hook
{
public:
	Hook(void* target, void* detour);
	~Hook();

	bool Install();
	bool Remove();

	template<class T>
	T GetOriginal() const
	{
		return (T)_trampoline;
	}

private:
	void* _target;
	void* _detour;
	void* _trampoline = nullptr;
};