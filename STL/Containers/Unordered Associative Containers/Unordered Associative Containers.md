---
type: hub
topic: stl
tags:
  - stl
  - hub
---
# Unordered Associative Containers

Hash tables. Average O(1) for lookup, insert and erase; no ordering.

## Containers

- [[unordered_set]]
- [[unordered_multiset]]
- [[unordered_map]]
- [[unordered_multimap]]

## Iterator invalidation

Read-only methods never invalidate iterators or references. Methods which modify the contents of a container may invalidate iterators and/or references, as summarized in this table. `reserve` before bulk inserts avoids rehashing, which keeps iterators valid.

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th rowspan="2">Category</th><th rowspan="2">Container</th><th colspan="2">After insertion, are...</th><th colspan="2">After erasure, are...</th><th rowspan="2">Conditionally</th></tr>
<tr><th>iterators valid?</th><th>references valid?</th><th>iterators valid?</th><th>references valid?</th></tr>
</thead>
<tbody>
<tr><td rowspan="2">Unordered associative containers</td><td rowspan="2"><code>unordered_set</code><br><code>unordered_multiset</code><br><code>unordered_map</code><br><code>unordered_multimap</code></td><td style="background:rgba(230,80,80,.30)">No</td><td rowspan="2" style="background:rgba(80,200,80,.30)">Yes</td><td colspan="2" style="background:rgba(128,128,128,.15)">N/A</td><td>Insertion caused rehash</td></tr>
<tr><td style="background:rgba(80,200,80,.30)">Yes</td><td colspan="2" style="background:rgba(240,210,60,.30)">Yes, except erased element(s)</td><td>No rehash</td></tr>
</tbody>
</table>
</div>

## Member function table

A ✔ means the container has that member. Left out as rarely used: `get_allocator`, the bucket interface (local iterators, `bucket`, `bucket_size`). Complexity and pitfalls are in each container note.

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th>Function</th><th><code>unordered_set</code></th><th><code>unordered_multiset</code></th><th><code>unordered_map</code></th><th><code>unordered_multimap</code></th></tr>
</thead>
<tbody>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Basics</th></tr>
<tr><td>constructor, destructor, <code>operator=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td>unique keys (a duplicate is rejected)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><td>duplicate keys allowed</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Iterators</th></tr>
<tr><td><code>begin</code>, <code>end</code> (forward iterators only, no <code>rbegin</code>)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Element access</th></tr>
<tr><td><code>at</code></td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><td><code>operator[]</code> (inserts a default value when the key is missing)</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Capacity</th></tr>
<tr><td><code>empty</code>, <code>size</code>, <code>max_size</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Modifiers</th></tr>
<tr><td><code>clear</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>insert</code>, <code>insert_range</code> (C++23)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>insert_or_assign</code> (C++17)</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><td><code>emplace</code>, <code>emplace_hint</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>try_emplace</code> (C++17)</td><td style="text-align:center;"></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><td><code>erase</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>swap</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>merge</code> (C++17)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>extract</code> (C++17)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Lookup</th></tr>
<tr><td><code>count</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>find</code>, <code>contains</code> (C++20)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>equal_range</code> (there is no <code>lower_bound</code> or <code>upper_bound</code>: the keys are not ordered)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Hash policy</th></tr>
<tr><td><code>load_factor</code>, <code>max_load_factor</code>, <code>rehash</code>, <code>reserve</code>, <code>bucket_count</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Observers</th></tr>
<tr><td><code>hash_function</code>, <code>key_eq</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
</tbody>
</table>
</div>

## Non-member function table

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th>Function</th><th><code>unordered_set</code></th><th><code>unordered_multiset</code></th><th><code>unordered_map</code></th><th><code>unordered_multimap</code></th></tr>
</thead>
<tbody>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Comparison</th></tr>
<tr><td><code>==</code>, <code>!=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="5" style="text-align:left;background:rgba(128,128,128,.15)">Other</th></tr>
<tr><td><code>std::swap</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>std::erase_if</code> (C++20)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
</tbody>
</table>
</div>

Reference: [cppreference, Containers library](https://en.cppreference.com/cpp/container#Associative_containers)

Back to [[Containers]]

