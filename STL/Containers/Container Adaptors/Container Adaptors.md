---
type: hub
topic: stl
tags:
  - stl
  - hub
---
# Container Adaptors

Wrappers that restrict an underlying container to one interface. No iterators.

## Containers

- [[stack]]
- [[queue]]
- [[priority_queue]]

## Iterator invalidation

Adaptors expose no iterators, so nothing can be invalidated from outside. Each adaptor holds an underlying container (`deque` by default, `vector` for `priority_queue`), which is not reachable, so the table is N/A.

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th rowspan="2">Category</th><th rowspan="2">Container</th><th colspan="2">After insertion, are...</th><th colspan="2">After erasure, are...</th><th rowspan="2">Conditionally</th></tr>
<tr><th>iterators valid?</th><th>references valid?</th><th>iterators valid?</th><th>references valid?</th></tr>
</thead>
<tbody>
<tr><td>Container adaptors</td><td style="background:rgba(128,128,128,.15)"><code>stack</code><br><code>queue</code><br><code>priority_queue</code></td><td colspan="2" style="background:rgba(128,128,128,.15)">N/A</td><td colspan="2" style="background:rgba(128,128,128,.15)">N/A</td><td>No iterators are exposed; the underlying container is private</td></tr>
</tbody>
</table>
</div>

## Member function table

A ✔ means the container has that member. `flat_set`, `flat_multiset`, `flat_map` and `flat_multimap` (C++23) are sorted-vector adaptors, not covered here; add notes when you meet them. Complexity and pitfalls are in each container note.

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th>Function</th><th><code>stack</code></th><th><code>queue</code></th><th><code>priority_queue</code></th></tr>
</thead>
<tbody>
<tr><th colspan="4" style="text-align:left;background:rgba(128,128,128,.15)">Basics</th></tr>
<tr><td>constructor, destructor, <code>operator=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td>default underlying container</td><td style="text-align:center;"><code>deque</code></td><td style="text-align:center;"><code>deque</code></td><td style="text-align:center;"><code>vector</code></td></tr>
<tr><th colspan="4" style="text-align:left;background:rgba(128,128,128,.15)">Element access</th></tr>
<tr><td><code>top</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>front</code>, <code>back</code></td><td style="text-align:center;"></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><th colspan="4" style="text-align:left;background:rgba(128,128,128,.15)">Capacity</th></tr>
<tr><td><code>empty</code>, <code>size</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><th colspan="4" style="text-align:left;background:rgba(128,128,128,.15)">Modifiers</th></tr>
<tr><td><code>push</code>, <code>push_range</code> (C++23)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>emplace</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>pop</code> (returns <code>void</code>)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
<tr><td><code>swap</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
</tbody>
</table>
</div>

## Non-member function table

<div style="overflow-x:auto; max-width:100%">
<table style="width:max-content; white-space:nowrap">
<thead>
<tr><th>Function</th><th><code>stack</code></th><th><code>queue</code></th><th><code>priority_queue</code></th></tr>
</thead>
<tbody>
<tr><th colspan="4" style="text-align:left;background:rgba(128,128,128,.15)">Comparison</th></tr>
<tr><td><code>==</code>, <code>!=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><td><code>&lt;</code>, <code>&lt;=</code>, <code>&gt;</code>, <code>&gt;=</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><td><code>&lt;=&gt;</code> (C++20)</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;"></td></tr>
<tr><th colspan="4" style="text-align:left;background:rgba(128,128,128,.15)">Other</th></tr>
<tr><td><code>std::swap</code></td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td><td style="text-align:center;background:rgba(80,200,80,.30)">✔</td></tr>
</tbody>
</table>
</div>

Reference: [cppreference, Containers library](https://en.cppreference.com/cpp/container#Associative_containers)

Back to [[Containers]]

