# Sane Break is a gentle break reminder that helps you avoid mindlessly skipping breaks
# Copyright (C) 2024-2026 Sane Break developers
# SPDX-License-Identifier: GPL-3.0-or-later

# /// script
# dependencies = [
#   "pillow",
#   "requests",
# ]
# ///

import argparse
import hashlib
import os
import re
import sys
from collections.abc import Iterator
from dataclasses import dataclass
from io import BytesIO
from pathlib import Path
from typing import Any
from xml.parsers import expat

import requests
from PIL import Image

WEBLATE_DEFAULT_PRIORITY = 100
MANUAL_PRIORITY_THRESHOLD = 500
DEFAULT_PRIORITY = 10
WEBLATE_API_ROOT = "https://hosted.weblate.org/api"
PROJECT_SLUG = "sane-break"
COMPONENT_SLUG = "sane-break"
SOURCE_LANGUAGE = "en"
REQUEST_TIMEOUT = 30
MAX_SCREENSHOT_DIMENSION = 2000
REPO_ROOT = Path(__file__).resolve().parent.parent
PREF_UI_PATH = REPO_ROOT / "src" / "app" / "pref-window.ui"

PRIORITIES: dict[str, int] = {
    # Core break UX
    "BreakWindow": 200,
    "BreakReminder": 200,
    "HeadsUpWindow": 200,
    "StatusTrayWindow": 200,
    "SanePreferences": 200,
    "LanguageSelect": 200,
    # Onboarding and primary preferences
    "WelcomeWindow": 190,
    "PrefWindow": 190,
    "PreferenceWindow": 190,
    # Interactive modes and dialogs
    "PostponeUI": 170,
    "FocusUI": 170,
    "FocusWindow": 170,
    "MeetingUI": 170,
    "MeetingWindow": 170,
    "MeetingPrompt": 170,
    "ProgramPickerDialog": 170,
    # Statistics and timeline
    "StatsWindow": 150,
    "DayTimelineWidget": 150,
    # Core warnings and dialogs
    "QCoreApplication": 130,
    "SaneBreakApp": 130,
    # CLI and IPC
    "Cli": 80,
    "CommandIpc": 80,
    # Platform plumbing
    "AutoStart": 60,
}

# Colors must match Weblate's ColorChoices.
LABELS: dict[str, tuple[str, str]] = {
    "core-ui": (
        "blue",
        "Tray menu, break overlay, heads-up banner, welcome dialog, and language selector",
    ),
    "preferences": (
        "teal",
        "Preferences window, settings controls, and program picker",
    ),
    "modes": (
        "purple",
        "Focus mode, meeting mode, and postpone dialogs",
    ),
    "stats": (
        "green",
        "Statistics window and daily timeline",
    ),
    "cli": (
        "orange",
        "Command-line interface and IPC messages",
    ),
    "system-errors": (
        "red",
        "Startup checks, autostart errors, and application warning dialogs",
    ),
}

CONTEXT_LABELS: dict[str, list[str]] = {
    "BreakWindow": ["core-ui"],
    "BreakReminder": ["core-ui"],
    "HeadsUpWindow": ["core-ui"],
    "StatusTrayWindow": ["core-ui"],
    "WelcomeWindow": ["core-ui"],
    "LanguageSelect": ["core-ui"],
    "SanePreferences": ["core-ui"],
    "PrefWindow": ["preferences"],
    "PreferenceWindow": ["preferences"],
    "ProgramPickerDialog": ["preferences"],
    "PostponeUI": ["modes"],
    "FocusUI": ["modes"],
    "FocusWindow": ["modes"],
    "MeetingUI": ["modes"],
    "MeetingWindow": ["modes"],
    "MeetingPrompt": ["modes"],
    "StatsWindow": ["stats"],
    "DayTimelineWidget": ["stats"],
    "Cli": ["cli"],
    "CommandIpc": ["cli"],
    "QCoreApplication": ["system-errors"],
    "SaneBreakApp": ["system-errors"],
    "AutoStart": ["system-errors"],
}


@dataclass(frozen=True)
class ScreenshotSpec:
    repo_path: str
    name: str
    contexts: tuple[str, ...] = ()


SCREENSHOTS: tuple[ScreenshotSpec, ...] = (
    ScreenshotSpec(
        "screenshots/break-window.png",
        "Break Window",
        ("BreakWindow", "BreakReminder", "SanePreferences"),
    ),
    ScreenshotSpec(
        "screenshots/heads-up-window.png",
        "Heads-Up Window",
        ("HeadsUpWindow",),
    ),
    ScreenshotSpec(
        "screenshots/welcome-window.png",
        "Welcome",
        ("WelcomeWindow", "LanguageSelect"),
    ),
    ScreenshotSpec(
        "screenshots/focus-window.png",
        "Focus",
        ("FocusUI", "FocusWindow"),
    ),
    ScreenshotSpec(
        "screenshots/meeting-window.png",
        "Meeting",
        ("MeetingUI", "MeetingWindow"),
    ),
    ScreenshotSpec(
        "screenshots/meeting-prompt.png",
        "Meeting Prompt",
        ("MeetingPrompt",),
    ),
    ScreenshotSpec(
        "screenshots/postpone-window.png",
        "Postpone",
        ("PostponeUI",),
    ),
    ScreenshotSpec(
        "screenshots/program-picker.png",
        "Program Picker",
        ("ProgramPickerDialog",),
    ),
    ScreenshotSpec(
        "screenshots/stats-window.png",
        "Statistics",
        ("StatsWindow", "DayTimelineWidget"),
    ),
    ScreenshotSpec("screenshots/pref-schedule.png", "Preference - Schedule"),
    ScreenshotSpec("screenshots/pref-reminder.png", "Preference - Reminder"),
    ScreenshotSpec("screenshots/pref-interface.png", "Preference - Interface"),
    ScreenshotSpec("screenshots/pref-pause.png", "Preference - Pause"),
    ScreenshotSpec("screenshots/pref-sound.png", "Preference - Sound"),
    ScreenshotSpec(
        "screenshots/pref-general.png",
        "Preference - General",
        ("LanguageSelect",),
    ),
    ScreenshotSpec("screenshots/pref-about.png", "Preference - About"),
)

PREF_WIDGET_SCREENSHOTS: dict[str, str] = {
    "breakPage": "screenshots/pref-schedule.png",
    "tabScheduleButton": "screenshots/pref-schedule.png",
    "controlBar": "screenshots/pref-schedule.png",
    "reminderPage": "screenshots/pref-reminder.png",
    "tabReminderButton": "screenshots/pref-reminder.png",
    "UIPage": "screenshots/pref-interface.png",
    "tabInterfaceButton": "screenshots/pref-interface.png",
    "pausePage": "screenshots/pref-pause.png",
    "tabPauseButton": "screenshots/pref-pause.png",
    "soundPage": "screenshots/pref-sound.png",
    "tabSoundButton": "screenshots/pref-sound.png",
    "generalPage": "screenshots/pref-general.png",
    "tabGeneralButton": "screenshots/pref-general.png",
    "aboutPage": "screenshots/pref-about.png",
    "tabAboutButton": "screenshots/pref-about.png",
}

MANAGED_SCREENSHOT_CONTEXTS: set[str] = {
    "PrefWindow",
    *(ctx for spec in SCREENSHOTS for ctx in spec.contexts),
}

INLINE_HTML_RE = re.compile(r"<(?:b|i|strong|code|a)\b")

INVARIANT_PLURAL_SOURCES: set[str] = {
    "%n min",
    "%n sec",
    "%n hours",
    "Every %n min",
    "Big break every %n min of work",
    "… and %n more",
}

UNIT_CHECK_FLAGS: dict[tuple[str, str], tuple[str, ...]] = {
    ("DayTimelineWidget", "Break"): ("ignore-reused",),
    ("PrefWindow", "Add program or pattern (e.g. obs, obs*.exe)…"): (
        "ignore-duplicate",
    ),
    ("PrefWindow", " sec"): ("ignore-same",),
    ("PrefWindow", " min"): ("ignore-same",),
    ("FocusUI", " min"): ("ignore-same",),
    ("PostponeUI", " min"): ("ignore-same",),
    ("PrefWindow", "<h3>Application</h3>"): ("ignore-same",),
    ("PrefWindow", "Countdown"): ("ignore-same",),
    ("PrefWindow", "Optional"): ("ignore-same",),
    ("PreferenceWindow", "Monochrome"): ("ignore-same",),
    ("PreferenceWindow", "%n min"): ("ignore-same",),
    ("PreferenceWindow", "%n sec"): ("ignore-same",),
    ("StatusTrayWindow", "%n min"): ("ignore-same",),
}

MANAGED_CHECK_FLAGS: set[str] = {
    "ignore-same-plurals",
    "ignore-xml-chars-around-tags",
    "ignore-newline-count",
    "ignore-end-semicolon",
    "ignore-duplicate",
    "ignore-reused",
    "ignore-same",
}


def desired_check_flags(context: str, source: str) -> list[str]:
    flags: set[str] = set()
    if source in INVARIANT_PLURAL_SOURCES:
        flags.add("ignore-same-plurals")
    if INLINE_HTML_RE.search(source):
        flags.add("ignore-xml-chars-around-tags")
    if context == "PrefWindow" and source.startswith(
        "Let's say you've configured it to 2 minutes."
    ):
        flags.add("ignore-newline-count")
    if context == "PostponeUI" and source.endswith(";"):
        flags.add("ignore-end-semicolon")
    flags.update(UNIT_CHECK_FLAGS.get((context, source), ()))
    return sorted(flags)


def update_extra_flags(
    flags: str, *, priority: int | None, check_flags: list[str] | None
) -> str | None:
    existing_tokens = [part.strip() for part in flags.split(",") if part.strip()]
    priority_tokens: list[str] = []
    existing_managed_checks: list[str] = []
    preserved_tokens: list[str] = []

    for token in existing_tokens:
        if token.startswith("priority:"):
            priority_tokens.append(token)
        elif token in MANAGED_CHECK_FLAGS:
            existing_managed_checks.append(token)
        else:
            preserved_tokens.append(token)

    if priority is None:
        new_priority_tokens = priority_tokens
    else:
        existing_priority = None
        for token in priority_tokens:
            try:
                existing_priority = int(token.split(":", 1)[1])
            except (ValueError, IndexError):
                pass  # invalid format, ignore
        if (
            existing_priority is not None
            and existing_priority >= MANUAL_PRIORITY_THRESHOLD
        ):
            new_priority_tokens = priority_tokens
        elif not priority_tokens and priority == WEBLATE_DEFAULT_PRIORITY:
            new_priority_tokens = []
        else:
            new_priority_tokens = [f"priority:{priority}"]

    if check_flags is None:
        new_check_tokens = existing_managed_checks
    else:
        new_check_tokens = sorted(set(check_flags))

    new_tokens = [*preserved_tokens, *new_priority_tokens, *new_check_tokens]
    if set(new_tokens) == set(existing_tokens) and len(new_tokens) == len(
        existing_tokens
    ):
        return None
    return ",".join(new_tokens)


def extract_label_ids(unit_labels: list[Any]) -> list[int]:
    ids: list[int] = []
    for item in unit_labels:
        if isinstance(item, dict):
            ids.append(int(item["id"]))
        else:
            ids.append(int(item))
    return ids


def compute_updated_label_ids(
    current_ids: list[int],
    desired_names: list[str],
    label_ids: dict[str, int],
    managed_ids: set[int],
) -> tuple[list[int] | None, list[str]]:
    preserved = [label_id for label_id in current_ids if label_id not in managed_ids]
    desired_ids: list[int] = []
    missing_names: list[str] = []

    for name in desired_names:
        if name in label_ids:
            desired_ids.append(label_ids[name])
        else:
            missing_names.append(name)

    new_ids = list(dict.fromkeys([*preserved, *desired_ids]))
    if set(new_ids) == set(current_ids) and not missing_names:
        return None, []
    return new_ids, missing_names


def parse_id_from_url(url: str) -> int:
    return int(url.split("?", 1)[0].rstrip("/").rsplit("/", 1)[-1])


def parse_pref_ui_ranges(ui_path: Path) -> list[tuple[int, int, str]]:
    ranges: list[tuple[int, int, str]] = []
    stack: list[tuple[str | None, int]] = []
    parser = expat.ParserCreate()

    def start_element(name: str, attrs: dict[str, str]) -> None:
        widget_name = attrs.get("name", "") if name == "widget" else ""
        matched = widget_name if widget_name in PREF_WIDGET_SCREENSHOTS else None
        stack.append((matched, parser.CurrentLineNumber))

    def end_element(_name: str) -> None:
        widget_name, start_line = stack.pop()
        if widget_name is not None:
            ranges.append(
                (
                    start_line,
                    parser.CurrentLineNumber,
                    PREF_WIDGET_SCREENSHOTS[widget_name],
                )
            )

    parser.StartElementHandler = start_element
    parser.EndElementHandler = end_element
    parser.Parse(ui_path.read_bytes(), True)
    return ranges


def extract_pref_ui_lines(location: str) -> list[int]:
    lines: list[int] = []
    for token in location.split(","):
        entry = token.strip()
        if ":" not in entry:
            continue
        path, line_str = entry.rsplit(":", 1)
        if path.endswith("pref-window.ui") and line_str.isdigit():
            lines.append(int(line_str))
    return lines


def compute_screenshot_units(
    units: list[dict[str, Any]], pref_ranges: list[tuple[int, int, str]]
) -> dict[str, set[int]]:
    desired: dict[str, set[int]] = {spec.repo_path: set() for spec in SCREENSHOTS}
    context_to_shots: dict[str, list[str]] = {}
    for spec in SCREENSHOTS:
        for ctx in spec.contexts:
            context_to_shots.setdefault(ctx, []).append(spec.repo_path)

    for unit in units:
        unit_id = int(unit["id"])
        context = unit.get("context", "")
        for repo_path in context_to_shots.get(context, ()):
            desired[repo_path].add(unit_id)
        if context == "PrefWindow":
            for line_num in extract_pref_ui_lines(unit.get("location", "") or ""):
                for start_line, end_line, repo_path in pref_ranges:
                    if start_line <= line_num <= end_line:
                        desired[repo_path].add(unit_id)

    return desired


def check_response(response: requests.Response) -> None:
    if not response.ok and response.text:
        print(
            f"Weblate API error ({response.status_code}) for {response.url}: "
            f"{response.text}",
            file=sys.stderr,
        )
    response.raise_for_status()


def prepare_screenshot_bytes(
    local_bytes: bytes, max_dim: int = MAX_SCREENSHOT_DIMENSION
) -> bytes:
    with Image.open(BytesIO(local_bytes)) as img:
        if img.width <= max_dim and img.height <= max_dim:
            return local_bytes
        scale = max_dim / max(img.width, img.height)
        new_size = (max(1, round(img.width * scale)), max(1, round(img.height * scale)))
        resized = img.resize(new_size, Image.Resampling.LANCZOS)
        buf = BytesIO()
        resized.save(buf, format="PNG")
        return buf.getvalue()


def iter_paginated(session: requests.Session, url: str) -> Iterator[dict[str, Any]]:
    next_url: str | None = url
    while next_url:
        response = session.get(next_url, timeout=REQUEST_TIMEOUT)
        check_response(response)
        data = response.json()
        yield from data["results"]
        next_url = data.get("next")


def fetch_source_units(session: requests.Session) -> list[dict[str, Any]]:
    units_url = (
        f"{WEBLATE_API_ROOT}/translations/{PROJECT_SLUG}/"
        f"{COMPONENT_SLUG}/{SOURCE_LANGUAGE}/units/?format=json"
    )
    return list(iter_paginated(session, units_url))


def sync_project_labels(session: requests.Session, *, dry_run: bool) -> dict[str, int]:
    labels_url = f"{WEBLATE_API_ROOT}/projects/{PROJECT_SLUG}/labels/"
    label_ids = {
        label["name"]: int(label["id"])
        for label in iter_paginated(session, f"{labels_url}?format=json")
    }

    for name, (color, description) in LABELS.items():
        if name in label_ids:
            continue
        if dry_run:
            print(f"[dry-run] create label {name} (color={color})")
            continue
        response = session.post(
            labels_url,
            json={"name": name, "color": color, "description": description},
            timeout=REQUEST_TIMEOUT,
        )
        check_response(response)
        created = response.json()
        label_ids[created["name"]] = int(created["id"])
        print(f"created label {created['name']} (id={created['id']}, color={color})")

    return label_ids


def format_source_preview(source: Any, limit: int = 60) -> str:
    text = source[0] if isinstance(source, list) and source else str(source)
    text = text.replace("\n", "\\n")
    if len(text) > limit:
        return text[: limit - 3] + "..."
    return text


def sync_units(
    session: requests.Session,
    units: list[dict[str, Any]],
    *,
    sync_priorities: bool,
    sync_flags: bool,
    sync_labels: bool,
    dry_run: bool,
) -> None:
    label_ids: dict[str, int] = {}
    managed_ids: set[int] = set()
    id_to_name: dict[int, str] = {}

    if sync_labels:
        label_ids = sync_project_labels(session, dry_run=dry_run)
        managed_ids = {label_ids[name] for name in LABELS if name in label_ids}
        id_to_name = {label_id: name for name, label_id in label_ids.items()}

    prefix = "[dry-run] " if dry_run else ""
    checked = 0
    updated = 0

    for unit in units:
        checked += 1
        context = unit.get("context", "")
        source = unit.get("source", "")
        src_text = source[0] if isinstance(source, list) and source else str(source)
        payload: dict[str, object] = {}
        changes: list[str] = []

        if sync_priorities or sync_flags:
            extra_flags = unit.get("extra_flags", "") or ""
            priority = (
                PRIORITIES.get(context, DEFAULT_PRIORITY) if sync_priorities else None
            )
            check_flags = desired_check_flags(context, src_text) if sync_flags else None
            new_extra_flags = update_extra_flags(
                extra_flags, priority=priority, check_flags=check_flags
            )
            if new_extra_flags is not None:
                payload["extra_flags"] = new_extra_flags
                changes.append(f"flags={new_extra_flags or '<none>'}")

        missing_names: list[str] = []
        if sync_labels:
            current_ids = extract_label_ids(unit.get("labels", []))
            desired_names = CONTEXT_LABELS.get(context, [])
            new_ids, missing_names = compute_updated_label_ids(
                current_ids, desired_names, label_ids, managed_ids
            )
            if new_ids is not None:
                # Weblate PATCH /api/units/{id}/ requires integer label IDs.
                if not missing_names:
                    payload["labels"] = new_ids
                label_names = [
                    id_to_name.get(label_id, f"id:{label_id}") for label_id in new_ids
                ]
                display_names = [*label_names, *missing_names]
                changes.append(f"labels={','.join(display_names) or '<none>'}")

        if not payload and not (dry_run and missing_names):
            continue

        updated += 1
        preview = format_source_preview(unit.get("source", ""))
        print(f"{prefix}[{context}] {' '.join(changes)} | {preview}")

        if not dry_run and payload:
            response = session.patch(
                unit["source_unit"], json=payload, timeout=REQUEST_TIMEOUT
            )
            check_response(response)

    action = "would update" if dry_run else "updated"
    print(f"checked {checked} units, {action} {updated}")


def sync_screenshots(
    session: requests.Session,
    units: list[dict[str, Any]],
    *,
    dry_run: bool,
) -> None:
    pref_ranges = parse_pref_ui_ranges(PREF_UI_PATH)
    desired_by_shot = compute_screenshot_units(units, pref_ranges)
    units_by_id = {int(unit["id"]): unit for unit in units}

    shots_url = (
        f"{WEBLATE_API_ROOT}/components/{PROJECT_SLUG}/"
        f"{COMPONENT_SLUG}/screenshots/?format=json"
    )
    existing = list(iter_paginated(session, shots_url))
    by_repo_path = {
        shot["repository_filename"]: shot
        for shot in existing
        if shot.get("repository_filename")
    }
    by_unlinked_name = {
        shot["name"]: shot for shot in existing if not shot.get("repository_filename")
    }

    prefix = "[dry-run] " if dry_run else ""
    created = 0
    updated_meta = 0
    uploaded_files = 0
    links_added = 0
    links_removed = 0

    for spec in SCREENSHOTS:
        local_path = REPO_ROOT / spec.repo_path
        local_bytes = local_path.read_bytes()
        upload_bytes = prepare_screenshot_bytes(local_bytes)
        scale_note = " (scaled to <=2000px)" if upload_bytes is not local_bytes else ""
        existing_shot = by_repo_path.get(spec.repo_path) or by_unlinked_name.get(
            spec.name
        )
        desired_ids = desired_by_shot[spec.repo_path]

        if existing_shot is None:
            created += 1
            if dry_run:
                print(
                    f"[dry-run] create screenshot {spec.name!r} ({spec.repo_path})"
                    f"{scale_note} and link {len(desired_ids)} units"
                )
                links_added += len(desired_ids)
                continue

            response = session.post(
                f"{WEBLATE_API_ROOT}/screenshots/",
                data={
                    "project_slug": PROJECT_SLUG,
                    "component_slug": COMPONENT_SLUG,
                    "language_code": SOURCE_LANGUAGE,
                    "name": spec.name,
                    "repository_filename": spec.repo_path,
                },
                files={"image": (local_path.name, upload_bytes, "image/png")},
                timeout=REQUEST_TIMEOUT,
            )
            check_response(response)
            created_data = response.json()
            # Weblate's ScreenshotCreateSerializer omits "id", returning "url".
            screenshot_id = (
                int(created_data["id"])
                if "id" in created_data
                else parse_id_from_url(created_data["url"])
            )
            print(
                f"created screenshot {spec.name!r} "
                f"(id={screenshot_id}, {spec.repo_path}){scale_note}"
            )
            current_ids: set[int] = set()
        else:
            screenshot_id = int(existing_shot["id"])
            screenshot_url = f"{WEBLATE_API_ROOT}/screenshots/{screenshot_id}/"

            if existing_shot.get("repository_filename") != spec.repo_path:
                updated_meta += 1
                print(
                    f"{prefix}set repository_filename={spec.repo_path} "
                    f"on screenshot {spec.name!r} (id={screenshot_id})"
                )
                if not dry_run:
                    response = session.patch(
                        screenshot_url,
                        json={"repository_filename": spec.repo_path},
                        timeout=REQUEST_TIMEOUT,
                    )
                    check_response(response)

            remote_response = session.get(
                existing_shot["file_url"], timeout=REQUEST_TIMEOUT
            )
            check_response(remote_response)
            upload_digest = hashlib.sha256(upload_bytes).hexdigest()
            remote_digest = hashlib.sha256(remote_response.content).hexdigest()
            if upload_digest != remote_digest:
                uploaded_files += 1
                print(
                    f"{prefix}upload image for screenshot "
                    f"{spec.name!r} ({spec.repo_path}){scale_note}"
                )
                if not dry_run:
                    upload_response = session.put(
                        f"{screenshot_url}file/",
                        files={"image": (local_path.name, upload_bytes, "image/png")},
                        timeout=REQUEST_TIMEOUT,
                    )
                    check_response(upload_response)

            current_ids = {
                parse_id_from_url(unit_url)
                for unit_url in existing_shot.get("units", [])
            }

        screenshot_units_url = f"{WEBLATE_API_ROOT}/screenshots/{screenshot_id}/units/"
        to_add = sorted(desired_ids - current_ids)
        to_remove = sorted(
            uid
            for uid in (current_ids - desired_ids)
            if uid in units_by_id
            and units_by_id[uid].get("context") in MANAGED_SCREENSHOT_CONTEXTS
        )

        for uid in to_add:
            links_added += 1
            unit = units_by_id[uid]
            preview = format_source_preview(unit.get("source", ""))
            print(
                f"{prefix}link screenshot {spec.name!r} <- "
                f"[{unit.get('context', '')}] {preview}"
            )
            if not dry_run:
                response = session.post(
                    screenshot_units_url,
                    json={"unit_id": uid},
                    timeout=REQUEST_TIMEOUT,
                )
                check_response(response)

        for uid in to_remove:
            links_removed += 1
            unit = units_by_id[uid]
            preview = format_source_preview(unit.get("source", ""))
            print(
                f"{prefix}unlink screenshot {spec.name!r} -/-> "
                f"[{unit.get('context', '')}] {preview}"
            )
            if not dry_run:
                response = session.delete(
                    f"{screenshot_units_url}{uid}/",
                    timeout=REQUEST_TIMEOUT,
                )
                check_response(response)

    verb = "would " if dry_run else ""
    print(
        f"screenshots: {verb}create {created}, {verb}update metadata {updated_meta}, "
        f"{verb}upload images {uploaded_files}, {verb}link {links_added}, "
        f"{verb}unlink {links_removed}"
    )


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description=(
            "Sync Weblate priorities, check flags, labels, and screenshots "
            "for Sane Break."
        )
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Preview changes without modifying Weblate.",
    )
    parser.add_argument(
        "--no-priorities",
        action="store_true",
        help="Skip syncing priority flags.",
    )
    parser.add_argument(
        "--no-flags",
        action="store_true",
        help="Skip syncing check-ignore flags.",
    )
    parser.add_argument(
        "--no-labels",
        action="store_true",
        help="Skip creating labels and syncing unit labels.",
    )
    parser.add_argument(
        "--no-screenshots",
        action="store_true",
        help="Skip syncing screenshots and screenshot-to-unit links.",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    sync_priorities = not args.no_priorities
    sync_flags = not args.no_flags
    sync_labels = not args.no_labels
    sync_shots = not args.no_screenshots

    if not sync_priorities and not sync_flags and not sync_labels and not sync_shots:
        print(
            "Nothing to sync (priorities, check flags, labels, and screenshots "
            "are all disabled)."
        )
        return

    api_key = os.getenv("WEBLATE_API_KEY")
    if not api_key:
        print(
            "Error: WEBLATE_API_KEY environment variable is not set.", file=sys.stderr
        )
        sys.exit(1)

    with requests.Session() as session:
        session.headers.update(
            {
                "User-Agent": "SaneBreak-WeblateSync/1.0",
                "Authorization": f"Token {api_key}",
            }
        )
        units = fetch_source_units(session)
        if sync_priorities or sync_flags or sync_labels:
            sync_units(
                session,
                units,
                sync_priorities=sync_priorities,
                sync_flags=sync_flags,
                sync_labels=sync_labels,
                dry_run=args.dry_run,
            )
        if sync_shots:
            sync_screenshots(session, units, dry_run=args.dry_run)


if __name__ == "__main__":
    main()
