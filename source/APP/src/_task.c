#include "_task.h"

s_tTask	hsCH_task_G[hsCH_MAX_TASKS];
tByte	Error_code_G;

///  注意，比起教程板，加了一个Co_op，在updata里加了个else抢占？所以正常按教程板后面加个,1就好了。。。
/***************************************************************
*  FunctionName: hsCH_Add_Task().
*  Description : add task.
*
*  Parameter   : *pFunciton: task callback function
*									Delay: ms.
*  return      : NULL.
*/
tByte	hsCH_Add_Task(void(*pFunciton)(void),
										tWord	Delay,
										tWord Period,
										tByte	Co_op)
{
	tByte index = 0;
	///  首先在队列中找到一个空隙
	while((hsCH_task_G[index].pTask != 0)	&&	(index < hsCH_MAX_TASKS))
	{
		index++;
	}
	///  是否已经到达队列的结尾
	if(index == hsCH_MAX_TASKS)
	{
		///  任务队列已满
		///  设置全局错误变量
		Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
		///  返回错误代码
		return hsCH_MAX_TASKS;
	}
	
	///  如果能运行到这里，则说明任务队列中有空间
	hsCH_task_G[index].pTask = pFunciton;
	hsCH_task_G[index].Delay = Delay;
	hsCH_task_G[index].Period = Period;
	hsCH_task_G[index].Co_op = Co_op;
	
	return index;
}  ///  这个函数就干了个判断任务数正确与否，赋值

/***************************************************************
*  FunctionName: hsCH_Updata().
*  Description : task  updata.
*
*  Parameter   : NULL.
*  return      : NULL.
*/
void hsCH_Updata(void)
{
	tByte index;
	for(index = 0;index <hsCH_MAX_TASKS;index++)
	{
		///  检查这里是否有任务
		if(hsCH_task_G[index].pTask)							
		{
			if((hsCH_task_G[index].Delay) == 0)	
			{
				///  任务需要运行
				if(hsCH_task_G[index].Co_op)
				{///  如果Co_op = 1，合作式任务，任务设置成就绪态，等待轮询
					hsCH_task_G[index].RunMe += 1;			
				}
				else  ///  所以这个else是干啥的？
				{///  否则立即在中断中执行
					///  意思是通过这个实现了合作式和抢占式？
					///  这个叫混合式，注意这里的说法是P247抢占式任务能中断合作式任务
					///  所以抢占式要只一个，并执行尽量短？也不一定就一个，就是复杂了，少用就好。。。
					(*hsCH_task_G[index].pTask)();			
					if(hsCH_task_G[index].Period == 0)	
					{															
						hsCH_task_G[index].pTask = 0;
					}
				}
				if(hsCH_task_G[index].Period)
				{
					///  调度周期性的任务再次运行
					hsCH_task_G[index].Delay = hsCH_task_G[index].Period;
				}
			}
			else																	
			{
				///  还没准备好运行,延迟-1  ///  所以这个就是定义上一个任务没执行完该咋办？就是等？
				///  错误的，看上面，这个delay=period，所以这里就定义了period的执行时间。。。
				///  且这个的else是if((hsCH_task_G[index].Delay) == 0)的else，也就是=0了，去执行换任务，否则继续执行
				hsCH_task_G[index].Delay -= 1;
				///  那么我在8s后没任务，这里又在做什么？？？
			}
		}
																					
	}
}  ///  当刷新函数确定某个任务需要运行时，将这个任务的RunMe标志加1 ,然后该任务将由调度程序执行
///  很合理的想法就是根据配置和当前时间确定执行啥



/***************************************************************
*  FunctionName: hsCH_Task_Delete().
*  Description :  task delete function.
*
*  Parameter   : index: task index.
*  return      : NULL.
*/
tByte hsCH_Task_Delete(tByte index)
{
	tByte ret;
	if(hsCH_task_G[index].pTask == 0)
	{
		//这里没有任务...？？？
		//设置全局错误变量
		Error_code_G = ERROR_SCH_CANOT_DELETE_TASK;
		ret = Error_code_G;
	}
	else
	{
		ret = RETURN_NORMOL;
	}
	hsCH_task_G[index].pTask = 0;
	hsCH_task_G[index].Delay = 0;
	hsCH_task_G[index].Period = 0;
	hsCH_task_G[index].RunMe = 0;
	return ret;
}

/***************************************************************
*  FunctionName: hsCH_Dispatch_Tasks().
*  Description :  task dispatch function.
*
*  Parameter   : index: task index.
*  return      : NULL.
*/
void hsCH_Dispatch_Tasks(void)
{
	tByte index;
	///  调度（运行）下一个任务（如果有任务就绪）
	for(index = 0;index < hsCH_MAX_TASKS;index++)
	{
		if((hsCH_task_G[index].RunMe > 0) && (hsCH_task_G[index].Co_op))
		{
			(*hsCH_task_G[index].pTask)();  ///  这里执行
			
			///  复位或者减少RunMe标志
			///  周期性的任务将自动地再次执行
			hsCH_task_G[index].RunMe -= 1;
			
			if(hsCH_task_G[index].Period == 0)  ///  这个priod怎么=0呢？。。。priod是设置的。。。
			///  Period：任务重复运行的（时标）间隔。如果设置为0，则任务将只执行一次。
			///  意思就是这个的if的意思就是执行一次需要执行一次的任务，然后删了该任务。。。
			///  具体的运行时间标度靠上面的updata里的delay=period。。。
			{
				hsCH_Task_Delete(index);
			}
		}
	}
	/*
	///  这里还有俩函数，这里没用，呃，似乎是没什么用。。。
	///  报告系统状况
	SCH_Report_Status();     
	///  这里调度器进入空闲模式
	SCH_Go_To_Sleep();
	*/
	
}
///  如果将刷新和调度函数分开，则当长任务运行的时候系统时标仍然能够被处理。
///  这意味着虽然发生任务“抖动”(漏掉的任务不能在正确的时间运行)，但这些任务最终将运行。
///  所以上面的意思就是我们需要计算一下每个任务的时间？所以上面的意思是一直卡顿一直延时？？？

///  if(i) == if(i != 0)

///  该书的笔记：关于延时，软件延时很常见，就是看一条代码的执行速度然后算，我们用的都是这个。
///  硬件延时就是配置计数器，到时间等溢出然后干xxx？？？好像从来没有见过欸。。。