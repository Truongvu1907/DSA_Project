import random

N = 10000
with open('input_1.txt', 'w') as f:
    data = [str(random.randint(1, 1000000)) for _ in range(N)]
    f.write(" ".join(data))
    
print(f"Đã sinh {N} số vào input.txt")