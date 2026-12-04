#pragma once

#include "g_string.h"

namespace representation
{
    union type{
        bool bl;
        int intgr;
        float flt;
        String strng;
        type* object;
    };

}