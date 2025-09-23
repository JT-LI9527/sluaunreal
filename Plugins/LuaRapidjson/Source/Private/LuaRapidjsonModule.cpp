// Tencent is pleased to support the open source community by making UnLua available.
// 
// Copyright (C) 2019 THL A29 Limited, a Tencent company. All rights reserved.
//
// Licensed under the MIT License (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at
//
// http://opensource.org/licenses/MIT
//
// Unless required by applicable law or agreed to in writing, 
// software distributed under the License is distributed on an "AS IS" BASIS, 
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. 
// See the License for the specific language governing permissions and limitations under the License.

#include "slua.h"
#include "LuaRapidjsonModule.h"


extern "C" int luaopen_rapidjson(NS_SLUA::lua_State * L);

void FLuaRapidjsonModule::StartupModule()
{
   // UnLua::FLuaEnv::OnCreated.AddStatic(&FLuaRapidjsonModule::OnLuaEnvCreated);
    NS_SLUA::LuaState::onInitEvent.AddStatic(&FLuaRapidjsonModule::OnLuaEnvCreated);
}

void FLuaRapidjsonModule::ShutdownModule()
{
    NS_SLUA::LuaState::onInitEvent.RemoveAll(this);
}

void FLuaRapidjsonModule::OnLuaEnvCreated(NS_SLUA::lua_State* L)
{
    lua_getglobal(L, "package");
    lua_getfield(L, -1, "preload");
    lua_pushcfunction(L, luaopen_rapidjson);
    lua_setfield(L, -2, "rapidjson");
    lua_pop(L, 2);
    //Env.AddBuiltInLoader(TEXT("rapidjson"), luaopen_rapidjson);
    //luaopen_rapidjson(L);
   // lua_pushcfunction(L, luaopen_rapidjson);
    //lua_setglobal(L, "rapidjson");
}

IMPLEMENT_MODULE(FLuaRapidjsonModule, LuaRapidjson)
