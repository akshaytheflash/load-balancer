import statistics

def analyze(filename, label):
    print(f"-------------{label.upper()} RESULTS------------")
    
    with open(filename, 'r') as fh:
        lines = fh.readlines()
    
    counts = [len(line.split()) for line in lines]
    
    # Print per-line token counts
    for c in counts:
        print(c)

    if counts:  # avoid division by zero
        mean = statistics.mean(counts)
        variance = statistics.variance(counts) if len(counts) > 1 else 0
        stdev = statistics.stdev(counts) if len(counts) > 1 else 0
        print("\n--- Statistics ---")
        print(f"Lines processed: {len(counts)}")
        print(f"Mean: {mean:.2f}")
        print(f"Variance: {variance:.2f}")
        print(f"Standard Deviation: {stdev:.2f}")
        print(f"Min: {min(counts)}")
        print(f"Max: {max(counts)}")
    else:
        print("No data found!")


inp = int(input("Enter your choice: 1 for default, 2 for murmur: "))

if inp == 1:
    analyze("results.txt", "default")
elif inp == 2:
    analyze("murmur_results.txt", "murmur")
else:
    print("Invalid choice!")
