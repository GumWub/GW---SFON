#pragma once
#include "types/g_string.h"
#include <typeindex>
#include <type_traits>
#include <vector>
#include "types/unit.h"
#include "modules/registry.h"


//This is the program's header

const gstd::String PROGRAM_NAME = "GW---SFON";
constexpr float VERR = 1.0;
const gstd::String VERR_Name = "BEDROCK";


Types supported_types[] = 
{
    {"int",typeid(int), Classification::variable},
    {"float",typeid(float), Classification::variable},
    {"double",typeid(double), Classification::variable},
    {"gstd::String",typeid(gstd::String), Classification::variable},
    {"uint64_t",typeid(uint64_t), Classification::variable},
    {"int64_t",typeid(int64_t), Classification::variable},
    {"uint8_t",typeid(uint8_t), Classification::variable},
    {"int8_t", typeid(int8_t), Classification::variable},
    {"char",typeid(char), Classification::variable},
    {"bool", typeid(bool), Classification::variable},
    {"object", typeid(std::vector<SFON::Unit>), Classification::container}
};