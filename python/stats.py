import sys
from collections import Counter
from typing import List

class StatisticsCalculator:
    def __init__(self, data: List[int]):
        self.data = data

    def mean(self) -> float:
        return 0.0 if not self.data else sum(self.data) / len(self.data)

    def median(self) -> float:
        if not self.data:
            return 0.0
        s = sorted(self.data)
        n = len(s)
        mid = n // 2
        if n % 2:
            return float(s[mid])
        return (s[mid-1] + s[mid]) / 2.0

    def mode(self) -> List[int]:
        if not self.data:
            return []
        c = Counter(self.data)
        maxc = max(c.values())
        return sorted([k for k, v in c.items() if v == maxc])

def main():
    if len(sys.argv) < 2:
        print(f"Usage: python3 {sys.argv[0]} <ints...>", file=sys.stderr)
        sys.exit(1)
    try:
        nums = [int(x) for x in sys.argv[1:]]
    except ValueError:
        print("All inputs must be integers.", file=sys.stderr)
        sys.exit(1)

    calc = StatisticsCalculator(nums)
    s = sorted(nums)
    print("Input (sorted):", s)
    print(f"Mean: {calc.mean():.6f}")
    print(f"Median: {calc.median():.6f}")
    print("Mode:", calc.mode())

if __name__ == "__main__":
    main()
