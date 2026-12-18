
n = int(input())

if n == 0:
    print ("0 0")
    exit(0)

maxn = 350 #OJO
mov = []
sig = [[1,0],[1,1],[0,1],[-1,1],[-1,0],[-1,-1],[0,-1],[1,-1]]
for i in range(maxn):
    pot = (1 << (i//2))
    mov.append([pot*sig[i%8][0], pot*sig[i%8][1]])

def log2(n):
    cont = -1
    while n: 
        n>>=1
        cont+=1
    return cont

def f(n):
    lg = int(log2(n))
    # print(n)
    if (1<<lg) == n: return mov[lg]
    
    dest = mov[lg+1]
    resto = f((1<<(lg+1)) - n)
    dest = [dest[0] + resto[1], dest[1] - resto[0]]
    return dest

ans = f(n)
print(ans[0], ans[1])
        
