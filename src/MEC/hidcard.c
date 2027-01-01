#include <string.h>
#include "MEC.h"

struct DNM_stReport* DNM_p_stReportDefaultInit(struct DNM_stReport* _p_stReport)
{
    memset(_p_stReport, 0, sizeof(*_p_stReport));
    return _p_stReport;
}
