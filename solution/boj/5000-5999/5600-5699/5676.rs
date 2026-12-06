// BOJ 5676 - 음주 코딩
// 난이도: Gold I
// 푼 날짜: 2024-01-24
// https://www.acmicpc.net/problem/5676

#![allow(unused_imports, dead_code)]

use std::collections::*;
use std::convert::{From, Into};
use std::io;
use std::io::Write;

#[derive(Copy, Clone, Debug)]
enum Sign {
    Zero,
    Positive,
    Negative,
}

impl std::ops::Mul for Sign {
    type Output = Sign;

    fn mul(self, rhs: Self::Output) -> Self::Output {
        match (self, rhs) {
            (Sign::Zero, _) | (_, Sign::Zero) => Sign::Zero,
            (Sign::Positive, Sign::Positive) | (Sign::Negative, Sign::Negative) => Sign::Positive,
            _ => Sign::Negative,
        }
    }
}

impl From<isize> for Sign {
    fn from(v: isize) -> Self {
        match v {
            0 => Self::Zero,
            v if v < 0 => Self::Negative,
            _ => Self::Positive,
        }
    }
}

impl Into<char> for Sign {
    fn into(self) -> char {
        match self {
            Self::Zero => '0',
            Self::Positive => '+',
            Self::Negative => '-',
        }
    }
}

#[derive(Debug)]
struct SegmentTree {
    inner: Vec<Sign>,
}

impl SegmentTree {
    pub fn new(n: usize) -> Self {
        Self {
            inner: vec![Sign::Zero; n * 4],
        }
    }

    pub fn update(&mut self, at: usize, v: Sign, l: usize, r: usize, index: usize) {
        if l == r {
            self.inner[index] = v;
        } else {
            let mid = (l + r) / 2;

            if at <= mid {
                self.update(at, v, l, mid, 2 * index);
            } else {
                self.update(at, v, mid + 1, r, 2 * index + 1);
            }

            self.inner[index] = self.inner[2 * index] * self.inner[2 * index + 1];
        }
    }

    pub fn query(&self, a: usize, b: usize, l: usize, r: usize, index: usize) -> Sign {
        if l > b || a > r {
            Sign::Positive
        } else if l >= a && r <= b {
            self.inner[index]
        } else {
            let mid = (l + r) / 2;

            self.query(a, b, l, mid, 2 * index) * self.query(a, b, mid + 1, r, 2 * index + 1)
        }
    }
}

fn solve() {
    let mut lines = io::stdin().lines();

    while let Some(line) = lines.next() {
        // println!("Parsing line: {:?}", &line);

        let v: Vec<usize> = line
            .unwrap()
            .trim()
            .split_whitespace()
            .map(|e| e.parse::<usize>().unwrap())
            .collect();
        let (n, k) = (v[0], v[1]);

        let mut segtree = SegmentTree::new(n);

        let signs: Vec<Sign> = lines
            .next()
            .unwrap()
            .unwrap()
            .trim()
            .split_whitespace()
            .map(|e| e.parse::<isize>().unwrap().into())
            .collect();

        for i in 0..n {
            segtree.update(i + 1, signs[i], 1, n, 1);
        }

        let mut output = String::new();
        for _ in 0..k {
            let nl = lines.next().unwrap().unwrap();
            let qline: Vec<&str> = nl.trim().split_whitespace().collect();
            let (arg1, arg2) = (
                qline[1].parse::<usize>().unwrap(),
                qline[2].parse::<isize>().unwrap(),
            );

            match qline[0] {
                "C" => {
                    let (i, v) = (arg1, arg2);
                    segtree.update(i, v.into(), 1, n, 1);
                }
                "P" => {
                    let (i, j) = (arg1, arg2 as usize);
                    let result = segtree.query(i, j, 1, n, 1);
                    output.push(result.into());
                }
                _ => panic!("wow"),
            }
        }

        println!("{}", output);
    }
}

fn main() {
    solve();
}
