# BOJ 16170 - 오늘의 날짜는?
# 난이도: Bronze V
# 푼 날짜: 2020-08-14
# https://www.acmicpc.net/problem/16170

import time
k= time.localtime()
print(k[0])
print('{0:0>2}'.format(k[1]))
print('{0:0>2}'.format(k[2]))
