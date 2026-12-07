n = int(input())
for i in range(n):
    h, w, n = map(int, input().split())
    print((n - 1) % h + 1, end="")
    print(f"{(n - 1) // h + 1:02d}")
