#ifndef _TASK_H
#define _TASK_H

#include "base_types.h"

typedef unsigned char	tByte;
typedef unsigned int	tWord;

#define hsCH_MAX_TASKS				6

#define 	RETURN_ERROR												0X00
#define 	RETURN_NORMOL												0X01
#define 	ERROR_SCH_CANOT_DELETE_TASK					0X02
#define		ERROR_SCH_TOO_MANY_TASKS						0X03

typedef struct
{
	void (*pTask)(void);				
	
	tWord	Delay;
	
	tWord	Period;
	
	tByte	RunMe;
	
	tByte	Co_op;
}s_tTask;

void hsCH_Updata(void);
tByte	hsCH_Add_Task(void (*pFunction) (void),  ///  任务指针
										tWord DELAY,  ///  延迟直到函数将（下一次）运行
										tWord	PERIOD,  ///  连续运行之间的间隔
										tByte	Co_op);  ///  当任务需要运行时（由调度器）+1
tByte	hsCH_Task_Delete(tByte TASK_INDEX);
void	hsCH_Dispatch_Tasks(void);

extern s_tTask hsCH_task_G[hsCH_MAX_TASKS];

#endif
