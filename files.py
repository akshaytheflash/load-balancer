fh = open("results.txt", 'r')
l = fh.readlines()

for i in l:
    print(len(i.split()))