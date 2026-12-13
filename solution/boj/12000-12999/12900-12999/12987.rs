// BOJ 12987 - Matrix Again
// 난이도: Gold I
// 푼 날짜: 2024-01-17
// https://www.acmicpc.net/problem/12987

#![allow(unused_imports, dead_code)]

use std::io;
use std::collections::*;
use std::io::Write;

type Matrix = Vec<Vec<i64>>;

fn mat_add(m1: &Matrix, m2: &Matrix, modular: i64) -> Matrix {
    let n = m1.len();
    let m = m1[0].len();

    let mut output = vec![vec![0; m]; n];

    for i in 0..n {
        for j in 0..m {
            output[i][j] = (m1[i][j] + m2[i][j]) % modular;
        }
    }

    output
}

fn mat_mul(m1: &Matrix, m2: &Matrix, modular: i64) -> Matrix {
    let n = m1.len();
    let l = m1[0].len();
    let m = m2[0].len();

    let mut output = vec![vec![0; m]; n];
    
    for i in 0..n {
        for j in 0..m {
            for k in 0..l {
                output[i][j] = (output[i][j] + m1[i][k] * m2[k][j]) % modular;
            }
        }
    }

    output
}

fn identity(n: usize) -> Matrix {
    let mut matrix = vec![vec![0; n]; n];

    for i in 0..n {
        matrix[i][i] = 1;
    }

    matrix
}

fn mat_pow(power: i64, modular: i64, matrix: &Matrix) -> Matrix {
    let mut p = power;
    let mut output = identity(matrix.len());
    let mut frame = matrix.clone();

    while p > 0 {
        if p % 2 != 0 {
            output = mat_mul(&output, &frame, modular);
        }

        frame = mat_mul(&frame, &frame, modular);

        p /= 2;
    }

    output
}

fn cal_matrix(k: i64, modular: i64, base: &Matrix) -> Matrix {
    let n = base.len();
    match k {
        1 => base.clone(),
        v if v % 2 == 0 => {
            let iden = identity(n);
            let half = mat_pow(v / 2, modular, base);
            let m1 = mat_add(&iden, &half, modular);
            let m2 = cal_matrix(v / 2, modular, base);

            mat_mul(&m1, &m2, modular)
        }
        v => {
            let m1 = mat_pow(v, modular, base);
            let m2 = cal_matrix(v - 1, modular, base);

            mat_add(&m1, &m2, modular)
        }
    }
}

fn solve() {
    let mut buffer = String::new();
    io::stdin().read_line(&mut buffer).expect("..");

    let args: Vec<i64> = buffer.trim().split(' ').map(|e| e.parse().unwrap()).collect();

    assert!(args.len() == 3);

    let n = args[0] as usize;
    let k = args[1];
    let m = args[2];

    let mut base_matrix: Matrix = vec![vec![0; n]; n];

    for i in 0..n {
        let mut inbuf = String::new();
        io::stdin().read_line(&mut inbuf).expect("..");
        
        base_matrix[i] = inbuf.trim().split(' ').map(|e| ((e.parse::<i64>().unwrap() % m) + m) % m).collect();
    }

    let answer = cal_matrix(k, m, &base_matrix);

    let mut lock = io::stdout().lock();

    for v in answer.iter() {
        for i in v.iter() {
            write!(lock, "{} ", i % m).unwrap();
        }
        writeln!(lock).unwrap();
    }
}

fn main() {
    solve();
}
