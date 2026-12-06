# BOJ 2504 - 괄호의 값
# 난이도: Gold V
# 푼 날짜: 2020-08-16
# https://www.acmicpc.net/problem/2504

a = input()
d = {'(':(')',2), '[':(']',3)}
s = []
val = []
for l in a:
    if l in d:
        try:
            val[len(s)] = val[len(s)]
        except:
            val.append(0)
        if l == '(':
            s.append('(')
        else:
            s.append('[')
        
    else:
        if len(s) == 0:
            try:
                val[0] = None
            except:
                val.append(None)
            break
        elif l in (')',']'):
            k = s.pop()
            if l == d[k][0]:
                if len(s)+1 < len(val):
                    u = val.pop()
                    val[-1] += u * d[k][1]
                else:
                    val[-1] += d[k][1]
            else:
                val[0] = None
                break
if len(s) != 0 or val[0] == None:
    print(0)
else:
    print(val[0])
