# Introduction

Welcome. This document explains what this project is, why it exists, and the values that guide how it's built.

---

## What Is This Project?

SunFarm is a high-performance computing tool designed to optimize solar panel layouts on any user-defined terrain. By simulating sunlight over a full year, accounting for terrain shading, and incorporating economic factors, SunFarm generates maximum energy production and profit while providing clear visual and data outputs. It's a command-line tool built in Rust for performance and safety, supporting multi-threading and optional GPU acceleration.

## Why Does It Exist?

Building a solar farm seems simple at first, but in practice, multiple factors influence performance: the sun moves throughout the day and year, terrain can block sunlight creating shading, panels cast shadows on each other, and layout and panel count directly affect energy yield and profitability. Without SunFarm, solar farm planners would need to use expensive proprietary software or manually estimate layouts without accurate year-round simulation data. SunFarm provides an open-source, scientifically rigorous alternative that balances "batteries included" defaults with full user control.

## Who Is It For?

SunFarm is designed for:
- Solar farm planners and engineers who need to optimize panel placement for real-world terrain
- Researchers studying solar energy optimization algorithms
- HPC users who need high-performance simulation tools for renewable energy projects
- Anyone designing solar installations who wants data-driven layout decisions based on annual energy yield and economic modeling

---

## Guiding Values

These values shape every decision in this project -- from architecture to naming to what gets built and what doesn't.

### Simplicity Over Cleverness

Simple code is easier to read, debug, and change. When two solutions work, choose the more obvious one. Clever code impresses no one when it breaks.

### Explicit Over Implicit

Make intent visible. Prefer clear names, obvious structure, and stated assumptions over magic, convention, and hidden behavior. Code should say what it does.

### Quality Over Speed

Shortcuts create debt. Write tests. Document decisions. Refactor when things get messy. Moving fast by cutting corners is an illusion -- you pay for it later, with interest.

### Test-First Thinking

Tests are not an afterthought. They are the first proof that something works, the specification of how it should behave, and the safety net that lets you change things confidently.

### Behavior Over Implementation

Tests should survive refactoring. Test what a thing does, not how it does it internally. If your tests break when you rename a private function, they are testing the wrong thing.

### Documentation in Git

All documentation lives in the repository as plain text. It is version controlled, reviewed in pull requests, and updated alongside the code it describes. Docs that live outside the repo rot.

### Commit to the Roadmap

Features are planned, not improvised. Every version has a clear goal. Work is done in small, complete increments -- each one shippable on its own.

---

These are not rules imposed from outside. They are conclusions drawn from building software, breaking it, fixing it, and learning from the experience. They exist to make the work better and the codebase something worth being proud of.
