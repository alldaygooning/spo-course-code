 
def main():
    n = int(input())
    tasks = list(map(int, input().split()))
    
    indexed_tasks = [(time, idx) for idx, time in enumerate(tasks)]
    indexed_tasks.sort()
    
    result = [idx for _, idx in indexed_tasks]
    
    print(" ".join(map(str, result)))

if __name__ == "__main__":
    main()
    