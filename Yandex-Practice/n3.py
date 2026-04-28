from sqlalchemy import false


def move(arr, k):
    k = arr%k
    return arr[-k:] + arr[:-k]


def main():

    n = int(input())
    kup = list(map(int, input().split()))

    for k in range(1,n):
        for m in range(k,n):
            ok = True
            prev1 = -1
            prev2 = -1
            for i in range(n):
                val1 = kup[(i+k)%n]
                val2 = kup[(i+m)%n]
                if val1 <= prev1 or val2 <= prev2:
                    ok = False
                    break
                prev1 = val1
                prev2 = val2
            if ok:
                print(k,m)
                return




if __name__ == '__main__':
    main()
