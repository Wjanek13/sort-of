# sort-of

A C++ sorting library. Sort of.

## Sorting algorithms

| Function | Description | Cursedness |
|:---|:---|:---:|
| `miracle_sort` | Waits indefinitely for the array to magically become sorted. | 95% |
| `bogo_sort` | Randomly shuffles the array until it happens to be sorted. | 90% |
| `simple_sort` | Replaces the array with `1, 2, 3, ..., n`. | 75% |
| `overflow_sort` | Attempts to write to the maximum possible integer index. | 100% |
| `unsort` | Shuffles the array until it is no longer sorted. | 85% |
| `maybe_sort` | Flips a coin to decide whether to sort the array. | 70% |
| `average_sort` | Calculates the average and replaces every element with it. | 90% |
| `stalin_sort` | Removes elements that don't follow the ascending order by replacing them with zero. | 95% |
| `ai_sort` | Sends the array to an AI and asks it to sort it. | 85% |
| `ls_sort` | Creates files named after the array elements and lets Linux `ls` sort them. | 100% |
| `quantum_sort` | Sorts the array, protects its memory, and waits for a segmentation fault to collapse its quantum state. | 100% |
| `half_sort` | Sorts only the first half of the array. The rest is someone else's problem. | 80% |
| `bitmap_sort` | Uses a bitmap-like counting approach to reconstruct the sorted array. | 45% |

## Dependencies

- C++17 or newer
- [libcurl](https://curl.se/libcurl/)
- [nlohmann/json](https://github.com/nlohmann/json)

## AI sorting

`ai_sort` requires a Groq API key.

Create a `.env` file in your working directory:

```env
GROQ_API_KEY=your_api_key_here
```

Get an API key from [Groq](https://console.groq.com/).

## Disclaimer

This library is not responsible for lost data, corrupted memory, existential crises, or questioning why you chose to sort an array this way.
