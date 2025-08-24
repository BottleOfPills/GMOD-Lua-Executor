#pragma once

#include "Logger.h"
#include "Hook.h"

#include <atomic>
#include <mutex>
#include <string>
#include <memory>

namespace LuaDefs
{
	struct lua_State;

	using luaL_loadstringFn = int(*)(lua_State* L, const char* s);
	inline luaL_loadstringFn luaL_loadstring = nullptr;

	using lua_settopFn = void(*)(lua_State* L, int value);
	inline lua_settopFn lua_settop = nullptr;

	using lua_gettopFn = int(*)(lua_State* L);
	inline lua_gettopFn lua_gettop = nullptr;
	inline lua_gettopFn o_lua_gettop = nullptr;

	using lua_pcallFn = int(*)(lua_State* L, int nargs, int nresults, int errFunc);
	inline lua_pcallFn lua_pcall = nullptr;

#define lua_pop(L, n) lua_settop(L, -(n)-1);
}

class Executor
{
public:
	static Executor& GetInstance();

	void Setup();
	void Shutdown();

	static int lua_gettop_hk(LuaDefs::lua_State* L)
	{
		static Executor& instance = GetInstance();
		std::string script;
		bool hasScript = false;

		{
			std::lock_guard<std::mutex> lock(instance._mutex);
			if (instance._hasPending)
			{
				script = instance._pendingScript;
				hasScript = true;
				instance._hasPending = false;
			}
		}

		auto original = instance._lua_settop_hk->GetOriginal<LuaDefs::lua_gettopFn>();

		if (!hasScript)
			return original(L);

		int oTop = original(L);

		if (LuaDefs::luaL_loadstring(L, script.c_str()) == 0)
		{
			if (LuaDefs::lua_pcall(L, 0, 0, 0) != 0)
			{
				LuaDefs::lua_pop(L, 1);
			}
		}
		else
		{
			LuaDefs::lua_pop(L, 1);
		}

		LuaDefs::lua_settop(L, oTop);

		return oTop;
	}

	void RunScript(const std::string& script);

private:
	Executor() = default;
	~Executor() = default;

	Executor(const Executor&) = delete;
	Executor& operator=(const Executor&) = delete;
	Executor(Executor&&) = delete;
	Executor& operator=(Executor&&) = delete;

private:
	std::unique_ptr<Hook> _lua_settop_hk = nullptr;
	bool _hasPending{ false };
	std::mutex _mutex;
	std::string _pendingScript;
};