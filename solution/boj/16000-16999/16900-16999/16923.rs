// BOJ 16923 - 다음 다양한 단어
// 난이도: Silver I
// 푼 날짜: 2024-01-22
// https://www.acmicpc.net/problem/16923

#![allow(unused_imports, dead_code)]

use std::io;
use std::collections::*;
use std::io::Write;

fn solve() {
    let mut s = String::new();

    io::stdin().read_line(&mut s).unwrap();
    s = s.trim().to_string();

    if s.as_str() == "zyxwvutsrqponmlkjihgfedcba" {
        println!("-1");
        return;
    }

    let mut chars = HashSet::<char>::new();

    for c in s.chars() {
        chars.insert(c);
    }

    if s.len() == 26 {
        for _ in 0..26 {
            let tail = s.pop().unwrap();
            chars.remove(&tail);

            for v in char::from_u32(tail as u32 + 1).unwrap()..='z' {
                if !chars.contains(&v) {
                    println!("{}{}", s, v);
                    return;
                }
            }
        }
    }
    else {
        for v in 'a'..='z' {
            if !chars.contains(&v) {
                println!("{}{}", s, v);
                break;
            }
        }
    }
}

fn main() {
    solve();
}
