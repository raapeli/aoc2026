use std::{cmp::Reverse, collections::HashMap};

fn main() {
    let input = include_str!("../input");

    let mut counts: HashMap<u32, usize> = HashMap::new();

    let nums = input.split_whitespace().map(|s| s.parse::<u32>().unwrap());

    nums.for_each(|s| *counts.entry(s).or_insert(0) += 1);

    let mut entries: Vec<_> = counts.iter().collect();
    entries.sort_unstable_by_key(|&(&number, &count)| (Reverse(count), number));

    let mut res = 1;

    for i in entries.iter().take(3) {
        res *= i.0;
        println!("{res}");
    }

    res = 1;
    for i in entries.iter().rev().take(3) {
        res *= i.0;
        println!("{res}: {:?}", i);
    }
}
