#!/usr/bin/env python3
"""Execution bridge between BigDickDonalds culinary plans and bcroner/GrabABot."""

import json
import subprocess
import sys


def dispatch_to_grababot(item_id: str, binary_path: str = "./build/bdd_cli") -> dict:
    raw = subprocess.check_output([binary_path, "--plan", item_id], text=True)
    plan = json.loads(raw)
    print(f"[GrabABot] Loaded {len(plan['trajectory_steps'])} actuator steps for {plan['recipe_id']}")
    for idx, step in enumerate(plan["trajectory_steps"], start=1):
        print(
            f"  Step {idx}: tool={step['tool']} action={step['action']} "
            f"T={step['temp_c']}C F={step['force_n']}N dt={step['duration_sec']}s"
        )
    return plan


if __name__ == "__main__":
    target = sys.argv[1] if len(sys.argv) > 1 else "double_quarter_smash"
    dispatch_to_grababot(target)
