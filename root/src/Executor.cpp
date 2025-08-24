#include "include/Executor.h"

Executor& Executor::GetInstance()
{
	static Executor instance;
	return instance;
}

void Executor::Setup()
{
	HMODULE luaLib = GetModuleHandleA("lua_shared.dll");

	LuaDefs::luaL_loadstring = (LuaDefs::luaL_loadstringFn)GetProcAddress(luaLib, "luaL_loadstring");
	LuaDefs::lua_settop = (LuaDefs::lua_settopFn)GetProcAddress(luaLib, "lua_settop");
	LuaDefs::lua_gettop = (LuaDefs::lua_gettopFn)GetProcAddress(luaLib, "lua_gettop");
	LuaDefs::lua_pcall = (LuaDefs::lua_pcallFn)GetProcAddress(luaLib, "lua_pcall");

	Logger::GetInstance().Log("LuaDefs::luaL_loadstring: {}\n", LuaDefs::luaL_loadstring);
	Logger::GetInstance().Log("LuaDefs::lua_settop: {}\n", LuaDefs::lua_settop);
	Logger::GetInstance().Log("LuaDefs::lua_gettop\n", LuaDefs::lua_gettop);
	Logger::GetInstance().Log("LuaDefs::lua_pcall: {}\n", LuaDefs::lua_pcall);

	_lua_settop_hk = std::make_unique<Hook>(LuaDefs::lua_gettop, Executor::lua_gettop_hk);
}

void Executor::Shutdown()
{
}

void Executor::RunScript(const std::string& script)
{
	std::lock_guard<std::mutex> lock(_mutex);
	_pendingScript = script;
	_hasPending = true;
}