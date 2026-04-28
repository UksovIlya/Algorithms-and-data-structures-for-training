NEG = -10**18

class DSU:
    def __init__(self):
        self.parent = {}
    def find(self,x):
        if x not in self.parent:
            self.parent[x]=x
        if self.parent[x]!=x:
            self.parent[x]=self.find(self.parent[x])
        return self.parent[x]
    def unite(self,a,b):
        a=self.find(a)
        b=self.find(b)
        if a!=b:
            self.parent[a]=b

def build_metro(grid,n,m):
    dsu = DSU()
    stations={}
    for i in range(n):
        for j in range(n):
            if grid[i][j]<-1:
                stations[grid[i][j]]=(i,j)
                dsu.find(grid[i][j])
    for _ in range(m):
        a,b=map(int,input().split())
        if a in stations and b in stations:
            dsu.unite(a,b)
    groups={}
    for sid,pos in stations.items():
        root=dsu.find(sid)
        groups.setdefault(root,[]).append(pos)
    return groups

def get_val(x):
    return max(0,x)

def add_metro(dp,stations,is_forward):
    if not stations:
        return
    # сортируем станции
    stations.sort()
    if not is_forward:
        stations.sort(reverse=True)
    for i1,j1 in stations:
        for i2,j2 in stations:
            if is_forward and i1<=i2 and j1<=j2:
                dp[i2][j2]=max(dp[i2][j2],dp[i1][j1])
            if not is_forward and i1>=i2 and j1>=j2:
                dp[i2][j2]=max(dp[i2][j2],dp[i1][j1])

def compute_forward(grid,n,metro):
    if grid[0][0]==-1 or grid[n-1][n-1]==-1:
        return None
    dp=[[NEG]*n for _ in range(n)]
    dp[0][0]=get_val(grid[0][0])
    for i in range(n):
        for j in range(n):
            if grid[i][j]==-1: continue
            val=get_val(grid[i][j])
            if i>0: dp[i][j]=max(dp[i][j],dp[i-1][j]+val)
            if j>0: dp[i][j]=max(dp[i][j],dp[i][j-1]+val)
    for stations in metro.values():
        add_metro(dp,stations,is_forward=True)
    if dp[n-1][n-1]==NEG:
        return None
    return dp

def compute_backward(grid,n,metro):
    dp=[[NEG]*n for _ in range(n)]
    dp[n-1][n-1]=get_val(grid[n-1][n-1])
    for i in range(n-1,-1,-1):
        for j in range(n-1,-1,-1):
            if grid[i][j]==-1: continue
            val=get_val(grid[i][j])
            if i+1<n: dp[i][j]=max(dp[i][j],dp[i+1][j]+val)
            if j+1<n: dp[i][j]=max(dp[i][j],dp[i][j+1]+val)
    for stations in metro.values():
        add_metro(dp,stations,is_forward=False)
    if dp[0][0]==NEG:
        return None
    return dp

def reconstruct_path(dp,grid,n):
    i,j=n-1,n-1
    path=[]
    while True:
        path.append((i,j))
        if i==0 and j==0:
            break
        val=get_val(grid[i][j])
        if i>0 and dp[i][j]==dp[i-1][j]+val:
            i-=1
        elif j>0 and dp[i][j]==dp[i][j-1]+val:
            j-=1
        else:
            if i>0: i-=1
            else: j-=1
    path.reverse()
    return path

def main():
    n=int(input())
    grid=[list(map(int,input().split())) for _ in range(n)]
    m=int(input())
    metro=build_metro(grid,n,m)
    forward_dp=compute_forward(grid,n,metro)
    if not forward_dp:
        print(0)
        return
    path=reconstruct_path(forward_dp,grid,n)
    # обнуляем после прямого маршрута
    grid2=[row[:] for row in grid]
    for i,j in path:
        grid2[i][j]=0
    backward_dp=compute_backward(grid2,n,metro)
    if not backward_dp:
        print(0)
        return
    total=forward_dp[n-1][n-1]+backward_dp[0][0]
    print(max(0,total))

if __name__=="__main__":
    main()