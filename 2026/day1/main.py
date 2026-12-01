
with open("input", "r") as file:
    lines = file.readlines()
    counter = {}
    for l in lines:
        counter[int(l)] = counter.get(int(l), 0) + 1

    sorted_ids = sorted(counter.items(), key=lambda item: item[1]) # or reversed=True for pt1

    p = 1
    for i in range(3):
        p *= sorted_ids[i][0]

    print("product", p)
