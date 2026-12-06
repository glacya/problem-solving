// BOJ 3013 - 부분 수열의 중앙값
// 난이도: Gold III
// 푼 날짜: 2024-01-20
// https://www.acmicpc.net/problem/3013

#![allow(unused_imports, dead_code)]

use std::io;
use std::collections::*;
use std::io::Write;

fn solve() {
    let mut s1 = String::new();
    let mut s2 = String::new();

    io::stdin().read_line(&mut s1).unwrap();
    io::stdin().read_line(&mut s2).unwrap();

    let v1: Vec<usize> = s1.trim().split_whitespace().into_iter().map(|e| e.parse::<usize>().unwrap()).collect();
    let v2: Vec<usize> = s2.trim().split_whitespace().into_iter().map(|e| e.parse::<usize>().unwrap()).collect();

    let n = v1[0];
    let b = v1[1];

    let mut left_map: BTreeMap<isize, usize> = BTreeMap::new();
    let mut right_map: BTreeMap<isize, usize> = BTreeMap::new();

    let mut lfull = 0;
    let mut rfull = 0;

    for i in 0..n {
        if v2[i] == b {
            break;
        }
        else if v2[i] < b {
            lfull -= 1;
        }
        else {
            lfull += 1;
        }
    }

    for i in 0..n {
        if v2[n - 1 - i] == b {
            break;
        }
        else if v2[n - 1 - i] < b {
            rfull -= 1;
        }
        else {
            rfull += 1;
        }
    }

    let mut ld = 0;

    for i in 0..n {
        let entry = left_map.entry(lfull - ld).or_insert(0);
        *entry += 1;

        if v2[i] == b {
            break;
        }
        else if v2[i] < b {
            ld -= 1;
        }
        else {
            ld += 1;
        }

    }

    let mut rd = 0;

    for i in 0..n {
        let entry = right_map.entry(rfull - rd).or_insert(0);
        *entry += 1;

        if v2[n - 1 - i] == b {
            break;
        }
        else if v2[n - 1 - i] < b {
            rd -= 1;
        }
        else {
            rd += 1;
        }
    }

    // println!("Leftmap: {:?}", left_map);
    // println!("Rightmap: {:?}", right_map);
    // println!("LD: {}, RD: {}", ld, rd);

    // let delta = ld + rd;

    let mut answer: u64 = 0;
    for (key, value) in left_map.iter() {
        let true_key = -*key;
        // println!("true key = {}", true_key);
        if let Some(v) = right_map.get(&true_key) {
            // println!("{}, {}, {}", key, value, v);
            answer += (*value as u64) * (*v as u64);
        }
    }

    println!("{}", answer);
}

fn main() {
    solve();
}
