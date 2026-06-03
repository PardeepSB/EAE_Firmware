#include "utils.hpp"

namespace utils
{
/*******************************************************************************
 * @brief Cap value between min and max limits.
 * 
 ******************************************************************************/
float CapMinMax(float val, float min, float max)
{
    if (val < min)
    {
        return min;
    }
    if (val > max)
    {
        return max;
    }
    return val;
}

};