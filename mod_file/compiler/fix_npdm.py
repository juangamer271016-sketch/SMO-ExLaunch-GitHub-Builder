import json

with open("build/npdm.json", "r") as f:
    data = json.load(f)

data["title_id"] = "0x0100000000010000"
data["main_thread_stack_size"] = "0x00100000"

with open("build/npdm.json", "w") as f:
    json.dump(data, f, indent=2)
