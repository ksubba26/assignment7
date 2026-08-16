"""
statistics_calculator.py
Object-oriented implementation (Python) of mean, median, and mode
calculations over a list of integers.

MSCS-632-M30 - Assignment 7: Multi-Paradigm Problem Solving

Design notes (object-oriented paradigm):
 - A StatisticsCalculator class encapsulates the dataset (state) and
   the mean/median/mode operations (behavior) together.
 - The raw data list and a derived dictionary (value -> frequency)
   are used as the core data structures, per the assignment spec.
 - Each statistic is a separate, single-purpose method, and a small
   private helper (_sorted_data) centralizes the sorting logic that
   median() depends on.
"""

from __future__ import annotations
from typing import List


class StatisticsCalculator:
    """Encapsulates a list of integers and statistics computed on it."""

    def __init__(self, data: List[int]) -> None:
        if not data:
            raise ValueError("data must be a non-empty list of integers")
        self._data: List[int] = list(data)  # defensive copy

    @property
    def data(self) -> List[int]:
        """Read-only view of the stored dataset."""
        return list(self._data)

    def _sorted_data(self) -> List[int]:
        return sorted(self._data)

    def mean(self) -> float:
        """Average of all integers in the dataset."""
        return sum(self._data) / len(self._data)

    def median(self) -> float:
        """Middle value of the sorted dataset (average of the two
        middle values when the length is even)."""
        ordered = self._sorted_data()
        n = len(ordered)
        mid = n // 2
        if n % 2 == 1:
            return float(ordered[mid])
        return (ordered[mid - 1] + ordered[mid]) / 2.0

    def frequency_table(self) -> dict:
        """Value -> occurrence-count dictionary for the dataset."""
        counts: dict = {}
        for value in self._data:
            counts[value] = counts.get(value, 0) + 1
        return counts

    def mode(self) -> List[int]:
        """List of the most frequently occurring integer(s), sorted
        ascending. Supports multi-modal datasets."""
        counts = self.frequency_table()
        max_count = max(counts.values())
        modes = [value for value, count in counts.items() if count == max_count]
        return sorted(modes)

    def summary(self) -> dict:
        """Convenience method bundling all three statistics."""
        return {
            "mean": self.mean(),
            "median": self.median(),
            "mode": self.mode(),
        }


def main() -> None:
    data = [4, 8, 6, 5, 3, 8, 9, 2, 8, 5, 5, 7]
    calculator = StatisticsCalculator(data)

    print(f"Dataset : {calculator.data}")
    print(f"Sorted  : {calculator._sorted_data()}")

    stats = calculator.summary()
    counts = calculator.frequency_table()
    modal_count = max(counts.values())

    print("\n--- Statistics ---")
    print(f"Mean    : {stats['mean']:.4f}")
    print(f"Median  : {stats['median']:.4f}")
    print(f"Mode    : {stats['mode']} (occurs {modal_count} time(s))")


if __name__ == "__main__":
    main()
