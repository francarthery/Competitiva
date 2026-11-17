s = input()
d = input()
m = input()

vs, vd, vm = 0,0,0
ps, pd, pm = 1,1,1
for i in range(len(s)-1, -1, -1):
    vs += int(s[i]) * ps
    ps <<= 1
    
for i in range(len(d)-1, -1, -1):
    vd += int(d[i]) * pd
    pd <<= 1
    
for i in range(len(m)-1, -1, -1):
    vm += int(m[i]) * pm
    pm <<= 1
    
if (vs >> (vd-1) > 0) and (vm >> (vd-1) > 0):
    print("Infinite money!")
    exit(0)

money = vm
cont, contdias = 0, 0
while money:
    money >>= 1
    # print(money)
    cont += 1
    contdias += 1
    if contdias == vd: 
        money += vs
        contdias = 0

# print(cont)
res = ""
while cont:
    if cont % 2: res += "1"
    else: res += "0"

    cont //= 2
    
# print(res)

resrev = ""
for i in range(len(str(res))-1, -1, -1):
    resrev += res[i]

print(resrev)
# print(s, vs)