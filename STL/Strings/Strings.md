---
type: hub
topic: stl
tags:
  - stl
  - hub
---
# Strings

Text handling in the standard library. `string` is a sequence of `char` like vector, but it lives in its own library, together with a non-owning view, character helpers and string streams.

## Notes

- [[string]]
- [[string_view]]
- [[cctype]]
- [[stringstream]]

## Which one to use

| Need | Use |
|---|---|
| Own and modify text | `string` |
| Read-only parameter, or slicing without copying (C++17) | `string_view` |
| Test or convert one character (`isdigit`, `tolower`) | `<cctype>` |
| Split on a delimiter, parse numbers out of text, build text with `<<` | `stringstream` |
| Convert a whole string to a number | `stoi`, `stoll`, `stod` (in [[string]]) |

Back to [[STL]]
