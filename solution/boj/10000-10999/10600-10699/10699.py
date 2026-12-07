# BOJ 10699 - 오늘 날짜
# 난이도: Bronze V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/10699

import time
k = time.localtime()
print(str(k[0])+"-"+'{0:02}'.format(k[1])+"-"+'{0:02}'.format(k[2]))
