//1.(1)your code
return a + (b - a) * rand() / RAND_MAX;
//(2)your code
return atanx + exp(x);
//(3)your code
double x = Solve(1e-4);
//2.若精度改为1e-8，可能导致收敛速度慢或陷入死循环
/*代码·问题：缺乏迭代次数限制，可能陷入死循环。搜索效率低。
修改思路：改为二分法或牛顿迭代法求方程的根。*/