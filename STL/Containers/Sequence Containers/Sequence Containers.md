---
type: hub
topic: stl
tags:
  - stl
  - hub
---
# Sequence Containers

Containers that keep elements in the order you put them. Pick `vector` unless you need something below.

## Containers

- [[array]]
- [[vector]]
- [[deque]]
- [[forward_list]]
- [[list]]

## Iterator invalidation

Read-only methods never invalidate iterators or references. Methods which modify the contents of a container may invalidate iterators and/or references, as summarized in this table.

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th rowspan="2">Category</th><th rowspan="2">Container</th><th colspan="2">After insertion, are...</th><th colspan="2">After erasure, are...</th><th rowspan="2">Conditionally</th></tr>
<tr><th>iterators valid?</th><th>references valid?</th><th>iterators valid?</th><th>references valid?</th></tr>
</thead>
<tbody>
<tr><td rowspan="8">Sequence containers</td><td style="background:rgba(128,128,128,.15)"><code>array</code></td><td colspan="2" style="background:rgba(128,128,128,.15)">N/A</td><td colspan="2" style="background:rgba(128,128,128,.15)">N/A</td><td style="background:rgba(128,128,128,.15)"></td></tr>
<tr><td rowspan="3"><code>vector</code></td><td colspan="2" style="background:rgba(230,80,80,.30)">No</td><td colspan="2" style="background:rgba(128,128,128,.15)">N/A</td><td>Insertion changed capacity</td></tr>
<tr><td colspan="2" style="background:rgba(80,200,80,.30)">Yes</td><td colspan="2" style="background:rgba(80,200,80,.30)">Yes</td><td>Before modified element(s) (for insertion only if capacity didn't change)</td></tr>
<tr><td colspan="2" style="background:rgba(230,80,80,.30)">No</td><td colspan="2" style="background:rgba(230,80,80,.30)">No</td><td>At or after modified element(s)</td></tr>
<tr><td rowspan="2"><code>deque</code></td><td rowspan="2" style="background:rgba(230,80,80,.30)">No</td><td style="background:rgba(80,200,80,.30)">Yes</td><td colspan="2" style="background:rgba(240,210,60,.30)">Yes, except erased element(s)</td><td>Modified first or last element</td></tr>
<tr><td style="background:rgba(230,80,80,.30)">No</td><td colspan="2" style="background:rgba(230,80,80,.30)">No</td><td>Modified middle only</td></tr>
<tr><td><code>list</code></td><td colspan="2" style="background:rgba(80,200,80,.30)">Yes</td><td colspan="2" style="background:rgba(240,210,60,.30)">Yes, except erased element(s)</td><td></td></tr>
<tr><td><code>forward_list</code></td><td colspan="2" style="background:rgba(80,200,80,.30)">Yes</td><td colspan="2" style="background:rgba(240,210,60,.30)">Yes, except erased element(s)</td><td></td></tr>
</tbody>
</table>
</div>

## Member function table

A ✔ means the container has that member. `forward_list` spells `insert`, `emplace`, `erase`, `merge` and `splice` with an `_after` suffix where marked. `basic_string` behaves like a `vector<char>` and is covered under Strings, not here. Left out as rarely used: `get_allocator`. Complexity and pitfalls are in each container note.

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th>Function</th><th><code>array</code></th><th><code>vector</code></th><th><code>deque</code></th><th><code>forward_list</code></th><th><code>list</code></th></tr>
</thead>
<tbody>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Basics</th></tr>
<tr><td>constructor, destructor, <code>operator=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>assign</code>, <code>assign_range</code> (C++23)</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>fill</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td></tr>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Iterators</th></tr>
<tr><td><code>begin</code>, <code>end</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>rbegin</code>, <code>rend</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Element access</th></tr>
<tr><td><code>at</code>, <code>operator[]</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;"></td></tr>
<tr><td><code>data</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td></tr>
<tr><td><code>front</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>back</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Capacity</th></tr>
<tr><td><code>empty</code>, <code>max_size</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>size</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>resize</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>capacity</code>, <code>reserve</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td></tr>
<tr><td><code>shrink_to_fit</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;"></td></tr>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Modifiers</th></tr>
<tr><td><code>clear</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>insert</code>, <code>insert_range</code> (C++23)</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔ (<code>_after</code>)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>emplace</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔ (<code>_after</code>)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>erase</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔ (<code>_after</code>)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>push_front</code>, <code>prepend_range</code>, <code>emplace_front</code>, <code>pop_front</code></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>push_back</code>, <code>emplace_back</code>, <code>append_range</code>, <code>pop_back</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>swap</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>merge</code>, <code>splice</code></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔ (<code>_after</code>)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>remove</code>, <code>remove_if</code>, <code>reverse</code>, <code>unique</code>, <code>sort</code></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
</tbody>
</table>
</div>

## Non-member function table

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th>Function</th><th><code>array</code></th><th><code>vector</code></th><th><code>deque</code></th><th><code>forward_list</code></th><th><code>list</code></th></tr>
</thead>
<tbody>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Comparison</th></tr>
<tr><td><code>==</code>, <code>!=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>&lt;</code>, <code>&lt;=</code>, <code>&gt;</code>, <code>&gt;=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>&lt;=&gt;</code> (C++20)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="6" style="text-align:left;background:rgba(128,128,128,.15)">Other</th></tr>
<tr><td><code>std::swap</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>std::erase</code> (C++20)</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>std::erase_if</code> (C++20)</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>std::get</code>, <code>std::to_array</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;"></td></tr>
</tbody>
</table>
</div>

Reference: [cppreference, Containers library](https://en.cppreference.com/cpp/container#Associative_containers)

Back to [[Containers]]


---

# Declaration and Initialization

```cpp
#include <seqcont>
using namespace std;

int main()
{
    // C++11 initializer list syntax:
    seqcon<T> seqContName1{value1, value2, value3, ...};
    std::seqcon<T> seqContName2(firstIterator, lastIterator); // Adds values  from first Iterator to before the lastIterator
    seqcon<T> seqContName3(seqContName1); // Initializes with the other container
    seqcon<T> seqContName4(size, value); // Initlizes the container with size and fills it up with value.
    const auto rg = {value1, value2, ...};
    seqcon<T> seqContName5(from_range, rg);
}
```
