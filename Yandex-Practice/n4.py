def main():
    S = input().rstrip()
    n = len(S)
    intervals = []

    #  сначала массивы и объекты
    stack = []
    start_stack = []
    for i, c in enumerate(S):
        if c in '[{':
            stack.append(c)
            start_stack.append(i)
        elif c == ']' and stack and stack[-1] == '[':
            start = start_stack.pop()
            stack.pop()
            intervals.append((start, i+1))
        elif c == '}' and stack and stack[-1] == '{':
            start = start_stack.pop()
            stack.pop()
            intervals.append((start, i+1))

    #  помечаем занятые позиции
    used = [False]*n
    for l,r in intervals:
        for i in range(l,r):
            used[i] = True

    #  строки (берём от " до следующей ", мусор внутри не важно)
    i = 0
    while i < n:
        if S[i] == '"' and not used[i]:
            start = i
            j = i + 1
            while j < n:
                if S[j] == '"':
                    break
                j += 1
            if j < n:
                intervals.append((start, j+1))
                for k in range(start, j+1):
                    used[k] = True
                i = j
        i += 1

    # числа вне объектов/массивов/строк
    i = 0
    while i < n:
        if (S[i] == '-' or S[i].isdigit()) and not used[i]:
            start = i
            if S[i] == '-':
                i += 1
            while i < n and S[i].isdigit():
                i += 1
            intervals.append((start, i))
            for k in range(start, i):
                used[k] = True
        else:
            i += 1

    # DP для максимальной суммы длин непересекающихся
    intervals.sort(key=lambda x: x[1])  # сортировка по правому концу
    m = len(intervals)
    dp = [0]*m
    prev = [-1]*m

    for i in range(m):
        l,r = intervals[i]
        j = -1
        for k in range(i-1,-1,-1):
            if intervals[k][1] <= l:
                j = k
                break
        prev[i] = j
        val = r-l
        if j != -1:
            val += dp[j]
        dp[i] = max(dp[i-1] if i>0 else 0, val)

    # восстановление выбранных интервалов
    res = []
    i = m-1
    while i >= 0:
        if i==0 or dp[i] != dp[i-1]:
            res.append(intervals[i])
            i = prev[i]
        else:
            i -= 1

    res.reverse()
    print(len(res), sum(r-l for l,r in res))
    for l,r in res:
        print(l,r)

if __name__ == '__main__':
    main()