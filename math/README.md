# The Math

This document explains the math that is used in the engine. In the explanations I will use concepts from linear algebra and trigonometry. Before I start, I will briefly go over the notation and definitions used in this context:

The corner of a triangle with all its data (position, color, normal) is here referred to as a **vertex**.

A **vector** is meant in the sense of linear algebra: an ordered tuple of numbers that can be added, scaled and multiplied by matrices. Depending on the context it describes a point in space, a direction with a length or a color.

| Notation                | What is meant                                                             |
| ----------------------- | ------------------------------------------------------------------------- |
| $\vec{v}$               | a vector, here the position of a vertex                                   |
| $\hat{N}$               | a unit vector (length 1)                                                  |
| $\lvert \vec{v} \rvert$ | the length of a vector                                                    |
| $M$                     | a matrix (capital letter)                                                 |
| $\vec{v}_{model}$       | the subscript names the space the vector is in                            |
| $\cdot$                 | multiplication of numbers and matrices, or the dot product of two vectors |
| $\odot$                 | component-wise multiplication of two vectors                              |

---

## Chapters
1. [Rendering](rendering.md)
